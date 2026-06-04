
// SilverMiniBrowserView.cpp: CSilverMiniBrowserView 类的实现
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "SilverMiniBrowser.h"
#endif

#include "SilverMiniBrowserDoc.h"
#include "SilverMiniBrowserView.h"
#include "HistoryDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CSilverMiniBrowserView

IMPLEMENT_DYNCREATE(CSilverMiniBrowserView, CHtmlView)

BEGIN_MESSAGE_MAP(CSilverMiniBrowserView, CHtmlView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CHtmlView::OnFilePrint)
	ON_COMMAND(ID_BROWSER_BACK, &CSilverMiniBrowserView::OnBrowserBack)
	ON_COMMAND(ID_BROWSER_FORWARD, &CSilverMiniBrowserView::OnBrowserForward)
	ON_COMMAND(ID_BROWSER_HOME, &CSilverMiniBrowserView::OnBrowserHome)
	ON_COMMAND(ID_BROWSER_HISTORY, &CSilverMiniBrowserView::OnBrowserHistory)
END_MESSAGE_MAP()

// CSilverMiniBrowserView 构造/析构

CSilverMiniBrowserView::CSilverMiniBrowserView() noexcept
{
	// TODO: 在此处添加构造代码

}

CSilverMiniBrowserView::~CSilverMiniBrowserView()
{
	SaveHistory();
}

void CSilverMiniBrowserView::LoadHistory()
{
	TCHAR szPath[MAX_PATH];
	GetModuleFileName(NULL, szPath, MAX_PATH);
	CString strDir(szPath);
	int nPos = strDir.ReverseFind(_T('\\'));
	if (nPos > 0) strDir = strDir.Left(nPos);
	CString strFile = strDir + _T("\\history.txt");

	// 文件不存在是正常情况（首次启动），静默忽略
	CStdioFile file;
	CFileException ex;
	if (file.Open(strFile, CFile::modeRead | CFile::typeText, &ex))
	{
		CString line;
		while (file.ReadString(line))
		{
			m_strHistory.AddTail(line);   // 保持 head = 最新
		}
		file.Close();
	}
}

BOOL CSilverMiniBrowserView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	return CHtmlView::PreCreateWindow(cs);
}

void CSilverMiniBrowserView::OnBeforeNavigate2(LPCTSTR lpszURL, DWORD nFlags, LPCTSTR lpszTargetFrameName, CByteArray& baPostedData, LPCTSTR lpszHeaders, BOOL* pbCancel)
{
	// TODO: 你的代码（去重 + AddHead + 容量控制）
	POSITION pos = m_strHistory.Find(lpszURL);
	if (pos != NULL) m_strHistory.RemoveAt(pos);
	m_strHistory.AddHead(lpszURL);
	while (m_strHistory.GetCount() > MAX_HISTORY)
		m_strHistory.RemoveTail();
	CHtmlView::OnBeforeNavigate2(lpszURL, nFlags, lpszTargetFrameName,
		baPostedData, lpszHeaders, pbCancel);
}

void CSilverMiniBrowserView::OnInitialUpdate()
{
	CHtmlView::OnInitialUpdate();

	Navigate2(_T("http://www.msn.com"), 0, nullptr, nullptr);

	LoadHistory();
}


// CSilverMiniBrowserView 打印



// CSilverMiniBrowserView 诊断

#ifdef _DEBUG
void CSilverMiniBrowserView::AssertValid() const
{
	CHtmlView::AssertValid();
}

void CSilverMiniBrowserView::Dump(CDumpContext& dc) const
{
	CHtmlView::Dump(dc);
}

CSilverMiniBrowserDoc* CSilverMiniBrowserView::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CSilverMiniBrowserDoc)));
	return (CSilverMiniBrowserDoc*)m_pDocument;
}
#endif //_DEBUG


// CSilverMiniBrowserView 消息处理程序
void CSilverMiniBrowserView::OnBrowserBack()
{
	GoBack();
}

void CSilverMiniBrowserView::OnBrowserForward()
{
	GoForward();
}

void CSilverMiniBrowserView::OnBrowserHome()
{
	GoHome();
}

void CSilverMiniBrowserView::OnBrowserHistory()
{
	CHistoryDlg dlg(this);
	dlg.DoModal();
}

void CSilverMiniBrowserView::SaveHistory()
{
	TCHAR szPath[MAX_PATH];
	GetModuleFileName(NULL, szPath, MAX_PATH);
	CString strDir(szPath);
	int nPos = strDir.ReverseFind(_T('\\'));
	if (nPos > 0) strDir = strDir.Left(nPos);
	CString strFile = strDir + _T("\\history.txt");

	CStdioFile file;
	if (file.Open(strFile, CFile::modeWrite | CFile::modeCreate | CFile::typeText))
	{
		// 从 head 开始遍历，文件第 1 行 = 最新
		POSITION pos = m_strHistory.GetHeadPosition();
		while (pos != NULL)
		{
			CString line = m_strHistory.GetNext(pos) + _T("\n");
			file.WriteString(line);
		}
		file.Close();
	}
}

