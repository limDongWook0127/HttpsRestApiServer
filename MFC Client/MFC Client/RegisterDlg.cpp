// RegisterDlg.cpp: 구현 파일
//

#include "pch.h"
#include "MFC Client.h"
#include "afxdialogex.h"
#include "RegisterDlg.h"
#include <argon2.h>
#include <nlohmann/json.hpp>
using json = nlohmann::json;
// RegisterDlg 대화 상자

IMPLEMENT_DYNAMIC(RegisterDlg, CDialogEx)

RegisterDlg::RegisterDlg(HttpClient* http, CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_REGISTER, pParent), m_http(http)
{

}

RegisterDlg::~RegisterDlg()
{
}

void RegisterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_ID, m_strID);
	DDX_Text(pDX, IDC_EDIT_PWF, m_strPW);
	DDX_Text(pDX, IDC_EDIT_PWC, m_strPWCheck);
}


BEGIN_MESSAGE_MAP(RegisterDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &RegisterDlg::OnBnClickedOk)
	ON_EN_CHANGE(IDC_EDIT_ID, &RegisterDlg::OnEnChangeEditId)
END_MESSAGE_MAP()


// RegisterDlg 메시지 처리기


void RegisterDlg::OnBnClickedOk()
{


	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE); //DODATAEXCHANGE를 해주는것 TRUE ->컨트롤에서 변수로 값넣어줌
	//"user123"ID 칸(컨트롤)에 입력하면 m_strID멤버변수에 넣어줌
	if (m_strID.IsEmpty() || m_strPW.IsEmpty() || m_strPWCheck.IsEmpty())
	{
		AfxMessageBox(L"아이디와 비밀번호를 모두 입력하시오.");
		return;
	}
	if (m_strPW != m_strPWCheck)
	{
		AfxMessageBox(L"비밀번호가 일치하지 않습니다");
		return;
	}
	CString response = m_http->RegisterID(m_strID, m_strPW);
	
	CT2CA conv(response, CP_UTF8);
	std::string utf8 = conv;
	json j = json::parse(utf8);

	std::string msg = j.value("msg", "");
	std::string reason = j.value("reason", "");
	CString message;
	int status = m_http->GetStatusCode();
		if (status == 200)
		{
			message.Format(L"%S", msg.c_str());
			AfxMessageBox(message);
			CDialogEx::OnOK();
		}
		else if (status == 400)
		{
			message.Format(L"%S", reason.c_str());
			AfxMessageBox(message);
			return;
		}
		else if (status == 500)
		{
			AfxMessageBox(L"서버 내부 오류");
			return;
		}
		else if (status == 409)
		{
			message.Format(L"%S", reason.c_str());
			AfxMessageBox(message);
			return;
		}
		else 
		{
			CString msg;
			msg.Format(L"등록 실패 (HTTP %d)", status);
			AfxMessageBox(msg);
			return;
		}
	
	
	
	CDialogEx::OnOK();

}


void RegisterDlg::OnEnChangeEditId()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// ENM_CHANGE가 있으면 마스크에 ORed를 플래그합니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
