
// MFC ClientDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "MFC Client.h"
#include "MFC ClientDlg.h"
#include "afxdialogex.h"
#include "PostDialog.h"
#include <nlohmann/json.hpp>
#ifdef _DEBUG
#define new DEBUG_NEW
#endif

using json = nlohmann::json;
// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

	// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CMFCClientDlg 대화 상자



CMFCClientDlg::CMFCClientDlg(HttpClient* http, CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MFC_CLIENT_DIALOG, pParent),
	m_http(http)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMFCClientDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CMFCClientDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_EN_CHANGE(IDC_EDIT1, &CMFCClientDlg::OnEnChangeEdit1)
	ON_BN_CLICKED(IDC_BUTTON2, &CMFCClientDlg::OnBnClickedButton2)
	ON_BN_CLICKED(IDC_BUTTON1, &CMFCClientDlg::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON3, &CMFCClientDlg::OnBnClickedButton3)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST2, &CMFCClientDlg::OnLvnItemchangedList2)
END_MESSAGE_MAP()


// CMFCClientDlg 메시지 처리기

BOOL CMFCClientDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_LIST2);
	pList->SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES); //줄수 선택 가능하도록
	pList->InsertColumn(0, L"ID", LVCFMT_LEFT, 50);
	pList->InsertColumn(1, L"사용자", LVCFMT_LEFT, 100);
	pList->InsertColumn(2, L"제목", LVCFMT_LEFT, 150);
	pList->InsertColumn(3, L"내용", LVCFMT_LEFT, 300);
	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CMFCClientDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CMFCClientDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CMFCClientDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CMFCClientDlg::OnEnChangeEdit1()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// ENM_CHANGE가 있으면 마스크에 ORed를 플래그합니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

/*get시 서버에서 클라로 json식으로 아래와같이 응답옴

[
  {"id":1,"title":"첫 글","content":"내용"},
  {"id":2,"title":"두 번째","content":"또 다른 내용"}
]

클라는 jsonstr에저장하고 utf-8변환을거쳐 std::string으로 변환함

json::parse(utf8str)에서는
std::map<Std::string, json> arr로 생각하면됨
그래서 arr["id"]이런식으로 값을 추출하는거
*/


void CMFCClientDlg::OnBnClickedButton2() //get
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString jsonstr = m_http->Get(L"/posts");
	if (jsonstr.IsEmpty()) 
	{
		AfxMessageBox(L"서버 응답 없음");
		return;
	}
	//else AfxMessageBox(jsonstr);  // 디버깅용으로 
	// 
	// 전체 표시

	// CString -> std::string (UTF-8 변환)
	CT2CA conv(jsonstr, CP_UTF8);
	std::string utf8Str = conv;

	json arr = json::parse(utf8Str); //배열이아니고 맵식으로 파싱해서 넣음


	// 간단히 JSON 파싱 (여기서는 문자열 검색 기반)
	CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_LIST2);
	pList->DeleteAllItems();

	int idx = 0;
	for (auto& item : arr)
	{
		CString id = UTF8ToCString(item["id"].dump());
		CString userId = UTF8ToCString(item["userid"].get<std::string>());
		CString title = UTF8ToCString(item["title"].get<std::string>());
		CString content = UTF8ToCString(item["content"].get<std::string>());

		pList->InsertItem(idx, id);
		pList->SetItemText(idx, 1, userId);
		pList->SetItemText(idx, 2, title);
		pList->SetItemText(idx, 3, content);

		idx++;
	}

}


void CMFCClientDlg::OnBnClickedButton1() //등록
{
	PostDialog dlg;
	if (dlg.DoModal() == IDOK)
	{
		CString title = dlg.m_title;
		CString content = dlg.m_content;

		if (title.IsEmpty() || content.IsEmpty()) {
			AfxMessageBox(L"제목과 내용을 입력하세요.");
			return;
		}

		// 서버에 POST 요청
		m_http->AddPost(title, content);
		// 상태코드 확인
		int status = m_http->GetStatusCode();
		try {
			if (status == 200) 
			{
				AfxMessageBox(L"등록 성공");
				OnBnClickedButton2(); // 새로고침
			}
			else if (status == 400) 
			{
				AfxMessageBox(L"잘못된 요청 (Bad Request)");
			}
			else if (status == 500) 
			{
				AfxMessageBox(L"서버 내부 오류");
			}
			else {
				CString msg;
				msg.Format(L"등록 실패 (HTTP %d)", status);
				AfxMessageBox(msg);
			}
		}
		catch (...) {
			AfxMessageBox(L"응답 처리 중 예외 발생");
		}
	}
}


void CMFCClientDlg::OnBnClickedButton3() //delete
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_LIST2);
	int SelectedLine = pList->GetNextItem(-1, LVNI_SELECTED); //매개변수(검색을 시작할 인덱스(-1은 맨앞부터),lvni_selected 선택된 아이템)) 
	if (SelectedLine == -1)
	{
		AfxMessageBox(L"삭제할 게시글을 선택하세요.");
		return;
	}
	// 첫 번째 컬럼(0번)에 ID 있다고 가정
	CString idStr = pList->GetItemText(SelectedLine, 0);

	// DELETE 요청 경로
	CString path;
	path.Format(L"/posts/%s", idStr);

	// 서버에 DELETE 요청 보내기
	CString res = m_http->Delete(path);

	//상태코드 확인
	int status = m_http->GetStatusCode();

	try {
		if (status == 200) {
			OnBnClickedButton2();
		}
		else if (status == 404) {
			AfxMessageBox(L"게시글 없음");
		}
		else {
			CString msg;
			msg.Format(L"삭제 실패 (HTTP %d)", status);
			AfxMessageBox(msg);
		}
	}
	catch (...) {
		AfxMessageBox(L"응답 처리 중 예외 발생");
	}
}
/*

등록 버튼(OnBnClickedButton1) → m_http.AddPost() → 끝나면 OnBnClickedButton2() 호출해서 리스트 갱신.

조회 버튼(OnBnClickedButton2) → m_http.Get("/posts") → 결과 파싱 후 CListCtrl 갱신.

삭제 버튼(OnBnClickedButton3) → m_http.Delete("/posts/{id}") → 성공 시 CListCtrl에서 행만 제거 (혹은 다시 GET).

*/

void CMFCClientDlg::OnLvnItemchangedList2(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;
}
// UTF-8 → CString 변환 함수
CString CMFCClientDlg::UTF8ToCString(const std::string& utf8)
{
	int size_needed = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), (int)utf8.size(), NULL, 0);
	CStringW wstr;
	MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), (int)utf8.size(), wstr.GetBuffer(size_needed), size_needed);
	wstr.ReleaseBuffer();
	return wstr;
}