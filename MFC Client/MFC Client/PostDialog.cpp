// PostDialog.cpp: 구현 파일
//

#include "pch.h"
#include "MFC Client.h"
#include "afxdialogex.h"
#include "PostDialog.h"


// PostDialog 대화 상자

IMPLEMENT_DYNAMIC(PostDialog, CDialogEx)

PostDialog::PostDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_POST_DIALOG, pParent)
	, m_title(_T(""))
	, m_content(_T(""))
{

}

PostDialog::~PostDialog()
{
}

void PostDialog::DoDataExchange(CDataExchange* pDX) //사용자가 확인버튼 누르면 실행 idc_edit1값이 m_title로 복사됨
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, m_title);
	DDX_Text(pDX, IDC_EDIT2, m_content);
}


BEGIN_MESSAGE_MAP(PostDialog, CDialogEx)
	ON_EN_CHANGE(IDC_EDIT1, &PostDialog::OnEnChangeEdit1)
	ON_EN_CHANGE(IDC_EDIT2, &PostDialog::OnEnChangeEdit2)
	ON_BN_CLICKED(IDOK, &PostDialog::OnBnClickedOk)
END_MESSAGE_MAP()


// PostDialog 메시지 처리기


void PostDialog::OnEnChangeEdit1()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// ENM_CHANGE가 있으면 마스크에 ORed를 플래그합니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void PostDialog::OnEnChangeEdit2()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// ENM_CHANGE가 있으면 마스크에 ORed를 플래그합니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void PostDialog::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CDialogEx::OnOK();
}
