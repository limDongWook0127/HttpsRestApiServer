#pragma once
#include "afxdialogex.h"
#include "HttpClient.h"
#include <nlohmann/json.hpp>
// LoginDlg 대화 상자
using json = nlohmann::json;
class LoginDlg : public CDialogEx
{
	DECLARE_DYNAMIC(LoginDlg)

public:
	LoginDlg(HttpClient* http, CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~LoginDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_LOGIN_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	HttpClient* m_http;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedButton1();
};
