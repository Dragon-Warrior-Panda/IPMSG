
// HTTP_COMDlg.h : header file
//

#pragma once
#include "afxcmn.h"


// CHTTP_COMDlg dialog
class CHTTP_COMDlg : public CDialogEx
{
// Construction
public:
	CHTTP_COMDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	enum { IDD = IDD_HTTP_COM_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()

private:
	CString m_strIpAddress;
	CString m_strMessage;
	CString m_strFilePath;
	CString m_strLog;
	CString m_strServerIp;
	bool SendUserMessage(CString sAddr, CString toAddr, CString msg, CString type);
	void CheckAndGet(CString sAddr);
	BOOL UploadFile(CString sAddr, const CString &localFilePath);
	BOOL DownloadFile(CString sAddr, CString remoteFileName, CString localFilePath);
public:
	afx_msg void OnBnClickedBtnSendMessage();
	afx_msg void OnBnClickedBtnSendFile();
	afx_msg void OnBnClickedServeraddrOk();
	afx_msg void OnBnClickedBtnOpen();
	CProgressCtrl m_Progress;
};
