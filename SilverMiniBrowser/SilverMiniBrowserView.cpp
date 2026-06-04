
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

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CSilverMiniBrowserView

IMPLEMENT_DYNCREATE(CSilverMiniBrowserView, CHtmlView)

BEGIN_MESSAGE_MAP(CSilverMiniBrowserView, CHtmlView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CHtmlView::OnFilePrint)
END_MESSAGE_MAP()

// CSilverMiniBrowserView 构造/析构

CSilverMiniBrowserView::CSilverMiniBrowserView() noexcept
{
	// TODO: 在此处添加构造代码

}

CSilverMiniBrowserView::~CSilverMiniBrowserView()
{
}

BOOL CSilverMiniBrowserView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	return CHtmlView::PreCreateWindow(cs);
}

void CSilverMiniBrowserView::OnInitialUpdate()
{
	CHtmlView::OnInitialUpdate();

	Navigate2(_T("http://www.example.com"), 0, nullptr, nullptr);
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
