#pragma once
#include "afxdialogex.h"


// PostDialog 대화 상자

class PostDialog : public CDialogEx
{
	DECLARE_DYNAMIC(PostDialog)

public:
	PostDialog(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~PostDialog();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_POST_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	CString m_title;
	CString m_content;

	afx_msg void OnEnChangeEdit1();
	afx_msg void OnEnChangeEdit2();
	afx_msg void OnBnClickedOk();
};
