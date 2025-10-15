#pragma once
#include "afxdialogex.h"
#include <string>
#include "HttpClient.h"


// RegisterDlg 대화 상자

class RegisterDlg : public CDialogEx
{
	DECLARE_DYNAMIC(RegisterDlg)

public:
	RegisterDlg(HttpClient* http, CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~RegisterDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_REGISTER }; //대화 상자 데이터가 일치하지 않으면 핸들러 연결로 넘어가지 않고 클래스 생성으로 넘어감
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	HttpClient* m_http;
	CString m_strID;
	CString m_strPW;
	CString m_strPWCheck;
	afx_msg void OnBnClickedOk();
	afx_msg void OnEnChangeEditId();
};
