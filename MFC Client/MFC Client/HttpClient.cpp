#include "pch.h"
#include "HttpClient.h"
#pragma comment(lib, "winhttp.lib")

HttpClient::HttpClient(const CString& host, int port)
	: m_host(host),
	m_port(port),
	m_statusCode(0),
	m_hSession(nullptr),
	m_hConnect(nullptr)
{
	m_hSession = WinHttpOpen(L"MFC Client/1.0", //winhttp 엔진을 초기화, http 스택 객체 생성
		WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
		WINHTTP_NO_PROXY_NAME,
		WINHTTP_NO_PROXY_BYPASS, 0);

	if (m_hSession)
	{
		m_hConnect = WinHttpConnect(m_hSession, m_host, m_port, 0); //호스트와 포트 대상으로 tcp 소켓 연결을 생성
	}
}

HttpClient::~HttpClient()
{
	if (m_hConnect)
		WinHttpCloseHandle(m_hConnect);
	if (m_hSession)
		WinHttpCloseHandle(m_hSession);
}

CString HttpClient::Get(const CString& path) {
	return SendRequest(L"GET", path, "", L"");
}

CString HttpClient::Post(const CString& path, const CStringA& bodyJson) {
	return SendRequest(L"POST", path, bodyJson, L"application/json");
}

CString HttpClient::Put(const CString& path, const CStringA& bodyJson) {
	return SendRequest(L"PUT", path, bodyJson, L"application/json");
}

CString HttpClient::Delete(const CString& path) {
	return SendRequest(L"DELETE", path, "", L"");
}

CString HttpClient::AddPost(const CString& title, const CString& content)
{
	CStringA json;
	CT2CA convTitle(title, CP_UTF8);
	CT2CA convContent(content, CP_UTF8);
	json.Format("{\"title\":\"%s\",\"content\":\"%s\"}", (LPCSTR)convTitle, (LPCSTR)convContent);

	return Post(L"/posts", json);
}

CString HttpClient::RegisterID(const CString& id, const CString& pw)
{

	CStringA json;
	CT2CA convId(id, CP_UTF8);
	CT2CA convPw(pw, CP_UTF8);
	json.Format("{\"id\":\"%s\",\"pw\":\"%s\"}", (LPCSTR)convId, (LPCSTR)convPw);
	return Post(L"/registerID", json);
}

CString HttpClient::Login(const CString& id, const CString& pw)
{
	CStringA json;
	CT2CA convId(id, CP_UTF8);
	CT2CA convPw(pw, CP_UTF8);
	json.Format("{\"id\":\"%s\",\"pw\":\"%s\"}", (LPCSTR)convId, (LPCSTR)convPw);
	return Post(L"/login", json);
}

CString HttpClient::SendRequest(const CString& method, const CString& path, const CStringA& body, const CString& contentType)
{
	CString result;
	if (!m_hSession || !m_hConnect)
		return L"";
	//핸드세이크 오버헤드 최소화를 위해 생성자에서 1회만 실행
	/*HINTERNET hSession = WinHttpOpen(L"MFC Client/1.0",
		WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
		WINHTTP_NO_PROXY_NAME,
		WINHTTP_NO_PROXY_BYPASS, 0);
	if (!hSession) return L"";*/

	//HINTERNET hConnect = WinHttpConnect(hSession, m_host, m_port, 0); //hsession으로 m_host와 m_port에 연결
	HINTERNET hRequest = WinHttpOpenRequest(m_hConnect, method, path, //요청하기 위한 메서드+url경로를 표현하는 핸들 생성
		NULL, WINHTTP_NO_REFERER,
		WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE); // 요청을 서버로 전송
	if (!hRequest)
		return L"";
	//keep-alive 설정
	WinHttpAddRequestHeaders(hRequest, L"Connection: keep-alive\r\n", -1, WINHTTP_ADDREQ_FLAG_ADD);

	if (!contentType.IsEmpty())
	{
		CString header;
		header.Format(L"Content-Type: %s", contentType.GetString()); // CString은 문자열을 소유/관리하는 클래스 %s는 const wchar_t*여야함
		WinHttpAddRequestHeaders(hRequest, header, -1, WINHTTP_ADDREQ_FLAG_ADD);
	}
	// JWT 토큰이 존재하면 Authorization 헤더 추가
	if (!m_token.empty())
	{
		// std::string → std::wstring 변환 (UTF-8 기준)
		std::wstring wToken = L"Authorization: Bearer " + std::wstring(m_token.begin(), m_token.end());
		WinHttpAddRequestHeaders(hRequest, wToken.c_str(), -1, WINHTTP_ADDREQ_FLAG_ADD);
	}
	//인증서 검증 옵션 설정 (테스트용일 때만)
	//직접 만든 self - signed 인증서를 사용할 경우,
	//WinHTTP이 기본적으로 “신뢰할 수 없는 인증서”로 거부할 수 있습니다.
	DWORD dwFlags =
		SECURITY_FLAG_IGNORE_UNKNOWN_CA |
		SECURITY_FLAG_IGNORE_CERT_CN_INVALID |
		SECURITY_FLAG_IGNORE_CERT_DATE_INVALID |
		SECURITY_FLAG_IGNORE_CERT_WRONG_USAGE;
	WinHttpSetOption(hRequest,
		WINHTTP_OPTION_SECURITY_FLAGS,
		&dwFlags,
		sizeof(dwFlags));


	DWORD dwSize = (DWORD)body.GetLength();
	bool sendOk = WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, //핸드세이크 및 네트워크 전송요청
		(LPVOID)(LPCSTR)body, dwSize, dwSize, 0);
	if (!sendOk)
	{
		if (GetLastError() == ERROR_WINHTTP_CONNECTION_ERROR)
		{
			if (m_hConnect)
				WinHttpCloseHandle(m_hConnect);

			m_hConnect = WinHttpConnect(m_hSession, m_host, m_port, 0);
			// 재연결 후 다시 요청
			sendOk = WinHttpSendRequest(hRequest,
				WINHTTP_NO_ADDITIONAL_HEADERS, 0,
				(LPVOID)(LPCSTR)body, dwSize, dwSize, 0);

			if (!sendOk)
			{
				WinHttpCloseHandle(hRequest);
				return L"";
			}
		}
		else
		{
			WinHttpCloseHandle(hRequest);
			return L"";
		}
	}
	
	if (!WinHttpReceiveResponse(hRequest, NULL))
	{
		WinHttpCloseHandle(hRequest);
		return L"";
	}

	//상태코드 읽기
	DWORD size = sizeof(m_statusCode);
	WinHttpQueryHeaders(hRequest,
		WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
		WINHTTP_HEADER_NAME_BY_INDEX,
		&m_statusCode, &size,
		WINHTTP_NO_HEADER_INDEX);

	DWORD dwAvailable = 0;
	do {
		DWORD dwDownloaded = 0;
		//WinHttpQueryDataAvailable 지금 읽을 수 있는 데이터 크기를 dwSize에 알려줌.
		if (!WinHttpQueryDataAvailable(hRequest, &dwAvailable)) break;
		if (dwAvailable == 0) break;

		std::vector<char> buffer(dwAvailable + 1);
		ZeroMemory(buffer.data(), dwAvailable + 1);
		//실제 응답 바디 데이터를 읽어와서 buffer에 채움
		if (!WinHttpReadData(hRequest, buffer.data(), dwAvailable, &dwDownloaded)) break;

		result += CA2W(buffer.data(), CP_UTF8); //char*를 wchar_t*로 변환
	} while (dwAvailable > 0);

	WinHttpCloseHandle(hRequest);
	return result;
}


