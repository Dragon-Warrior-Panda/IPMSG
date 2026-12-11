
// HTTP_COMDlg.cpp : implementation file
//

#include "stdafx.h"
#include "HTTP_COM.h"
#include "HTTP_COMDlg.h"
#include "afxdialogex.h"
#include <winhttp.h>
#include <string>
#include <time.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CHTTP_COMDlg dialog



CHTTP_COMDlg::CHTTP_COMDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CHTTP_COMDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CHTTP_COMDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PROGRESS, m_Progress);
}

BEGIN_MESSAGE_MAP(CHTTP_COMDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_TIMER()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BTN_SEND_MESSAGE, &CHTTP_COMDlg::OnBnClickedBtnSendMessage)
	ON_BN_CLICKED(IDC_BTN_SEND_FILE, &CHTTP_COMDlg::OnBnClickedBtnSendFile)
	ON_BN_CLICKED(IDC_SERVERADDR_OK, &CHTTP_COMDlg::OnBnClickedServeraddrOk)
	ON_BN_CLICKED(IDC_BTN_OPEN, &CHTTP_COMDlg::OnBnClickedBtnOpen)
END_MESSAGE_MAP()


// CHTTP_COMDlg message handlers

BOOL CHTTP_COMDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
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

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	m_Progress.SetRange(0, 100);
	m_Progress.SetPos(0);
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CHTTP_COMDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CHTTP_COMDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CHTTP_COMDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CHTTP_COMDlg::OnBnClickedBtnSendMessage()
{
	// TODO: Add your control notification handler code here
	GetDlgItemText(IDC_IPADDRESS, m_strIpAddress);
	GetDlgItemText(IDC_EDIT_MESSAGE, m_strMessage);

	// 1. JSON payload
	if (SendUserMessage(m_strServerIp, m_strIpAddress, m_strMessage, L"msg")){
		CTime curTime = CTime::GetCurrentTime();
		CString strTime = curTime.Format(_T("%Y-%m-%d %H:%M:%S"));
		m_strLog += strTime + L"\r\nTo:" + m_strIpAddress + L"\r\nMessage:" + m_strMessage + L"\r\n\r\n";
	}
	else {
		m_strLog += "Error occurred.\r\n";
	}
	SetDlgItemText(IDC_EDIT_LOG, m_strLog);
}

bool CHTTP_COMDlg::SendUserMessage(CString sAddr, CString toAddr, CString msg, CString type)
{
	CStringA formdata = "to="+(CStringA)toAddr+"&msg="+(CStringA)msg+"&type="+(CStringA)type;
	// 2. Initialize WinHTTP
	HINTERNET hSession = WinHttpOpen(
		L"MFC HTTP Client",
		WINHTTP_ACCESS_TYPE_NO_PROXY,
		WINHTTP_NO_PROXY_NAME,
		WINHTTP_NO_PROXY_BYPASS,
		0
		);

	if (!hSession){
		//m_strLog += "http open failed\r\n";
		return false;
	}

	// 3. Connect to HTTP server
	HINTERNET hConnect = WinHttpConnect(
		hSession,
		sAddr,
		INTERNET_DEFAULT_HTTP_PORT,
		0
		);

	if (!hConnect)
	{
		WinHttpCloseHandle(hSession);
		//m_strLog += "Http connect failed\r\n";
		return false;
	}

	// 4. Create POST request
	HINTERNET hRequest = WinHttpOpenRequest(
		hConnect,
		L"POST",
		L"/sendmsg.php",
		NULL,
		WINHTTP_NO_REFERER,
		WINHTTP_DEFAULT_ACCEPT_TYPES,
		0
		);

	if (!hRequest)
	{
		WinHttpCloseHandle(hConnect);
		WinHttpCloseHandle(hSession);
		//m_strLog += "Open request failed.\r\n";
		return false;
	}

	// 5. Set HTTP headers
	LPCWSTR headers =
		L"Content-Type: application/x-www-form-urlencoded\r\n";

	// 6. Send HTTP POST request
	BOOL result = WinHttpSendRequest(
		hRequest,
		headers,
		(DWORD)-1L,
		(LPVOID)(LPCSTR)formdata,
		(DWORD)formdata.GetLength(),
		(DWORD)formdata.GetLength(),
		0
		);
	// 7. Receive HTTP response
	if (result)
	{
		result = WinHttpReceiveResponse(
			hRequest,
			NULL
			);
		//m_strLog += "sent response\r\n";
	}
	if (!result)
	{
		DWORD error = GetLastError();

		CString message;
		message.Format(
			L"WinHttpSendRequest failed. Error code: %lu",
			error
			);

		AfxMessageBox(message);

		WinHttpCloseHandle(hConnect);
		WinHttpCloseHandle(hSession);
		return false;
	}
	// 8. Check HTTP status code
	DWORD statusCode = 0;
	DWORD statusSize = sizeof(statusCode);

	if (result)
	{
		WinHttpQueryHeaders(
			hRequest,
			WINHTTP_QUERY_STATUS_CODE |
			WINHTTP_QUERY_FLAG_NUMBER,
			WINHTTP_HEADER_NAME_BY_INDEX,
			&statusCode,
			&statusSize,
			WINHTTP_NO_HEADER_INDEX
			);
		//m_strLog += "received response.\r\n";
	}

	// 9. Clean up
	WinHttpCloseHandle(hRequest);
	WinHttpCloseHandle(hConnect);
	WinHttpCloseHandle(hSession);

	return result && statusCode >= 200 && statusCode < 300;
}


void CHTTP_COMDlg::OnBnClickedBtnSendFile()
{
	// TODO: Add your control notification handler code here
	GetDlgItemText(IDC_IPADDRESS, m_strIpAddress);
	GetDlgItemText(IDC_EDIT_MESSAGE, m_strMessage);
	
	if (m_strFilePath.IsEmpty()){
		AfxMessageBox(_T("Please select a file to send"));
		return;
	}
	if (UploadFile(m_strServerIp, m_strFilePath) && SendUserMessage(m_strServerIp, m_strIpAddress, m_strFilePath.Mid(m_strFilePath.ReverseFind(L'/') + 1), L"file"))
	{
		CTime curTime = CTime::GetCurrentTime();
		CString strTime = curTime.Format(_T("%Y-%m-%d %H:%M:%S"));
		m_strLog += strTime + L"\r\nTo:" + m_strIpAddress + L"\r\nFile:" + m_strFilePath + L"\r\n\r\n";
		SetDlgItemText(IDC_EDIT_LOG, m_strLog);
		AfxMessageBox(_T("Uploaded successfully"));
		return;
	}
}


void CHTTP_COMDlg::OnTimer(UINT_PTR nIDEvent)
{
	TRACE(_T("Hello"));
	CheckAndGet(m_strServerIp);
}

void CHTTP_COMDlg::CheckAndGet(CString sAddr)
{
	HINTERNET hSession = NULL;
	HINTERNET hConnect = NULL;
	HINTERNET hRequest = NULL;

	DWORD errorCode = ERROR_SUCCESS;

	CString response;

	//1.Initialize Win HTTP
	hSession = WinHttpOpen(
		L"MyHttpClient",
		WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
		WINHTTP_NO_PROXY_NAME,
		WINHTTP_NO_PROXY_BYPASS,
		0
		);
	if (!hSession)
	{
		return;
	}

	//2. Connect to HTTP Server
	hConnect = WinHttpConnect(
		hSession,
		sAddr,
		INTERNET_DEFAULT_HTTP_PORT, 
		0
		);
	if (!hConnect)
	{
		WinHttpCloseHandle(hSession);
		return;
	}

	//3.Create HTTP Get Request

	{
		CString requestPath = L"/checkandgetmsg.php";

		DWORD requestFlags = 0;

		hRequest = WinHttpOpenRequest(
			hConnect,
			L"GET",
			requestPath,
			NULL,
			WINHTTP_NO_REFERER,
			WINHTTP_DEFAULT_ACCEPT_TYPES,
			0
			);
	}
	if (!hRequest)
	{
		WinHttpCloseHandle(hConnect);
		WinHttpCloseHandle(hSession);
		return;
	}
	//4. Send HTTP Request
	if (!WinHttpSendRequest(
		hRequest,
		WINHTTP_NO_ADDITIONAL_HEADERS,
		0,
		WINHTTP_NO_REQUEST_DATA,
		0, 0, 0))
	{
		WinHttpCloseHandle(hConnect);
		WinHttpCloseHandle(hSession);
		WinHttpCloseHandle(hRequest);
		return;
	}
	// 5. Receive server response
	if (!WinHttpReceiveResponse(hRequest, NULL))
	{
		WinHttpCloseHandle(hConnect);
		WinHttpCloseHandle(hSession);
		WinHttpCloseHandle(hRequest);
		return;
	}

	//6. Read Response
	while (true)
	{
		DWORD bytesAvailable = 0;

		if (!WinHttpQueryDataAvailable(
			hRequest, &bytesAvailable))
		{
			WinHttpCloseHandle(hConnect);
			WinHttpCloseHandle(hSession);
			WinHttpCloseHandle(hRequest);
			return;
		}
		if (bytesAvailable == 0)
			break;

		char *buffer = new char[bytesAvailable];

		DWORD bytesRead = 0;
		BOOL result = WinHttpReadData(hRequest, buffer, bytesAvailable, &bytesRead);

		if (!result){
			delete[] buffer;
			WinHttpCloseHandle(hConnect);
			WinHttpCloseHandle(hSession);
			WinHttpCloseHandle(hRequest);
			return;
		}

		response.Append(CString(buffer), bytesRead);
		delete[] buffer;
	}

	int pos = 0;
	CString token;
	while (!(token = response.Tokenize(_T("$%$%$%"), pos)).IsEmpty())
	{
		int sub_pos = 0;
		CString from = token.Tokenize(_T("!@#"), sub_pos);
		CString date = token.Tokenize(_T("!@#"), sub_pos);
		CString msg = token.Tokenize(_T("!@#"), sub_pos);
		CString type = token.Tokenize(_T("!@#"), sub_pos);

		if (type == "file"){
			m_strLog += date + L"\r\nFrom:" + from + L"\r\nFile:" + msg + L"\r\n\r\n";
			DownloadFile(m_strServerIp, msg, _T("C:/Downloads/") + msg);
			AfxMessageBox(_T("File Received\r\nFilename:") + msg);
		}
		else{
			m_strLog += date + L"\r\nFrom:" + from + L"\r\nMessage:" + msg + L"\r\n\r\n";
		}
	}

	if (!response.IsEmpty())
		SetDlgItemText(IDC_EDIT_LOG, m_strLog);
}

void CHTTP_COMDlg::OnBnClickedServeraddrOk()
{
	// TODO: Add your control notification handler code here
	GetDlgItemText(IDC_SERVERIP, m_strServerIp);
	SetTimer(1, 1000, NULL);
	AfxMessageBox(_T("Server Ip was set"));
}


void CHTTP_COMDlg::OnBnClickedBtnOpen()
{
	// TODO: Add your control notification handler code here
	CFileDialog dlg(
		TRUE,               // TRUE = Open dialog
		NULL,               // Default file extension
		NULL,               // Initial filename
		OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST,
		_T("All Files (*.*)|*.*||")
		);

	if (dlg.DoModal() == IDOK)
	{
		m_strFilePath = dlg.GetPathName();
		SetDlgItemText(IDC_EDIT_FILEPATH, m_strFilePath);
		m_strFilePath.Replace(_T("\\"), _T("/"));
	}
}

BOOL CHTTP_COMDlg::UploadFile(CString sAddr, const CString& localFilePath)
{
	HINTERNET hSession = WinHttpOpen(
		L"MFC HTTP Client",
		WINHTTP_ACCESS_TYPE_NO_PROXY,
		WINHTTP_NO_PROXY_NAME,
		WINHTTP_NO_PROXY_BYPASS,
		0
		);

	if (!hSession){
		//m_strLog += "http open failed\r\n";
		return false;
	}

	// 3. Connect to HTTP server
	HINTERNET hConnect = WinHttpConnect(
		hSession,
		sAddr,
		INTERNET_DEFAULT_HTTP_PORT,
		0
		);

	if (!hConnect)
	{
		WinHttpCloseHandle(hSession);
		return false;
	}
	HANDLE hFile = CreateFile(
		localFilePath,
		GENERIC_READ,
		FILE_SHARE_READ,
		NULL,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL,
		NULL
		);
	if (hFile == INVALID_HANDLE_VALUE)
		return FALSE;

	LARGE_INTEGER fileSize;

	if (!GetFileSizeEx(hFile, &fileSize) ||
		fileSize.QuadPart > MAXDWORD)
	{
		CloseHandle(hFile);
		return FALSE;
	}
	// Extract filename from path
	CString fileName =
		localFilePath.Mid(
		localFilePath.ReverseFind(L'\\') + 1
		);

	CString headers;
	headers.Format(
		L"Content-Type: application/octet-stream\r\n"
		L"X-File-Name: %s\r\n",
		fileName.GetString()
		);
	HINTERNET hRequest = WinHttpOpenRequest(
		hConnect,
		L"POST",
		L"/upload.php",
		NULL,
		WINHTTP_NO_REFERER,
		WINHTTP_DEFAULT_ACCEPT_TYPES,
		0
		);

	if (!hRequest)
	{
		CloseHandle(hFile);
		return FALSE;
	}
	BOOL success = WinHttpSendRequest(
		hRequest,
		headers,
		-1L,
		WINHTTP_NO_REQUEST_DATA,
		0,
		(DWORD)fileSize.QuadPart,
		0
		);

	BYTE buffer[64 * 1024];
	DWORD totalRead = 0;

	while (success)
	{
		DWORD bytesRead = 0;

		if (!ReadFile(
			hFile,
			buffer,
			sizeof(buffer),
			&bytesRead,
			NULL))
		{
			success = FALSE;
			break;
		}
		if (bytesRead == 0)
			break;

		DWORD bytesWritten = 0;

		if (!WinHttpWriteData(
			hRequest,
			buffer,
			bytesRead,
			&bytesWritten))
		{
			success = FALSE;
			break;
		}

		if (bytesWritten != bytesRead)
		{
			success = FALSE;
			break;
		}
		// Update progress bar
		totalRead += bytesRead;
		int progress = totalRead / fileSize.QuadPart * 100;
		m_Progress.SetPos(progress);
	}
	if (success)
	{
		success = WinHttpReceiveResponse(
			hRequest,
			NULL
			);
	}

	CloseHandle(hFile);
	WinHttpCloseHandle(hRequest);

	return success;
}

BOOL CHTTP_COMDlg::DownloadFile(CString sAddr, CString remoteFileName, CString localFilePath)
{
	HINTERNET hSession = WinHttpOpen(
		L"MFC HTTP Client",
		WINHTTP_ACCESS_TYPE_NO_PROXY,
		WINHTTP_NO_PROXY_NAME,
		WINHTTP_NO_PROXY_BYPASS,
		0
		);

	if (!hSession){
		//m_strLog += "http open failed\r\n";
		return false;
	}

	// 3. Connect to HTTP server
	HINTERNET hConnect = WinHttpConnect(
		hSession,
		sAddr,
		INTERNET_DEFAULT_HTTP_PORT,
		0
		);

	if (!hConnect)
	{
		WinHttpCloseHandle(hSession);
		return false;
	}
	// Construct HTTP request path
	CString requestPath;
	requestPath.Format(
		L"/download.php?file=%s",
		remoteFileName.GetString()
		);
	// Create HTTP GET request
	HINTERNET hRequest = WinHttpOpenRequest(
		hConnect,
		L"GET",
		requestPath,
		NULL,
		WINHTTP_NO_REFERER,
		WINHTTP_DEFAULT_ACCEPT_TYPES,
		0
		);

	if (!hRequest)
		return FALSE;

	// Send HTTP request
	BOOL success = WinHttpSendRequest(
		hRequest,
		WINHTTP_NO_ADDITIONAL_HEADERS,
		0,
		WINHTTP_NO_REQUEST_DATA,
		0,
		0,
		0
		);

	if (!success)
	{
		WinHttpCloseHandle(hRequest);
		return FALSE;
	}

	// Receive HTTP response
	if (!WinHttpReceiveResponse(hRequest, NULL))
	{
		WinHttpCloseHandle(hRequest);
		return FALSE;
	}

	// Check HTTP status code
	DWORD statusCode = 0;
	DWORD statusSize = sizeof(statusCode);

	if (!WinHttpQueryHeaders(
		hRequest,
		WINHTTP_QUERY_STATUS_CODE |
		WINHTTP_QUERY_FLAG_NUMBER,
		WINHTTP_HEADER_NAME_BY_INDEX,
		&statusCode,
		&statusSize,
		WINHTTP_NO_HEADER_INDEX))
	{
		WinHttpCloseHandle(hRequest);
		return FALSE;
	}

	if (statusCode != 200)
	{
		WinHttpCloseHandle(hRequest);
		return FALSE;
	}

	// Create destination file
	HANDLE hFile = CreateFile(
		localFilePath,
		GENERIC_WRITE,
		0,
		NULL,
		CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL,
		NULL
		);

	if (hFile == INVALID_HANDLE_VALUE)
	{
		WinHttpCloseHandle(hRequest);
		return FALSE;
	}

	BYTE buffer[64 * 1024];

	// Read response body and save it to disk
	while (TRUE)
	{
		DWORD bytesRead = 0;

		if (!WinHttpReadData(
			hRequest,
			buffer,
			sizeof(buffer),
			&bytesRead))
		{
			success = FALSE;
			break;
		}

		// No more data
		if (bytesRead == 0)
			break;

		DWORD bytesWritten = 0;

		if (!WriteFile(
			hFile,
			buffer,
			bytesRead,
			&bytesWritten,
			NULL))
		{
			success = FALSE;
			break;
		}

		if (bytesWritten != bytesRead)
		{
			success = FALSE;
			break;
		}
	}

	CloseHandle(hFile);
	WinHttpCloseHandle(hRequest);

	return success;
}