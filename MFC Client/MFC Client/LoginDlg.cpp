// LoginDlg.cpp: 구현 파일
//

#include "pch.h"
#include "MFC Client.h"
#include "afxdialogex.h"
#include "LoginDlg.h"
#include "RegisterDlg.h"
// LoginDlg 대화 상자

IMPLEMENT_DYNAMIC(LoginDlg, CDialogEx)

LoginDlg::LoginDlg(HttpClient* http, CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_LOGIN_DIALOG, pParent), m_http(http)
{

}

LoginDlg::~LoginDlg()
{
}

void LoginDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(LoginDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &LoginDlg::OnBnClickedOk)
    ON_BN_CLICKED(IDC_BUTTON1, &LoginDlg::OnBnClickedButton1)
END_MESSAGE_MAP()


// LoginDlg 메시지 처리기


void LoginDlg::OnBnClickedOk()
{
    CString strID, strPW;
    GetDlgItemText(IDC_EDIT1_id, strID);
    GetDlgItemText(IDC_EDIT1_pw, strPW);

    CString response = m_http->Login(strID, strPW); //서버에 로그인 요청
    CT2CA conv(response, CP_UTF8);
    std::string utf8 = conv;

    json res = json::parse(utf8);
    if (res.contains("token")&& m_http->GetStatusCode() == 200)
    {
        std::string token = res["token"];
        m_http->SetToken(token);
        CDialogEx::OnOK();// → DoModal()이 IDOK로 리턴됨
    }
    else
    {
        AfxMessageBox(L"아이디 또는 비밀번호가 올바르지 않습니다.");
        return; // 다이얼로그 닫히지 않음
    }
}


void LoginDlg::OnBnClickedButton1()
{
    // TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
    RegisterDlg RegisterDlg(m_http);
    RegisterDlg.DoModal();
}
