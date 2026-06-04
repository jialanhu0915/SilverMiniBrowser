
// SilverMiniBrowserView.h: CSilverMiniBrowserView 类的接口
//

#pragma once
#include "SilverMiniBrowserDoc.h"

class CSilverMiniBrowserView : public CHtmlView
{
protected: // 仅从序列化创建
	CSilverMiniBrowserView() noexcept;
	DECLARE_DYNCREATE(CSilverMiniBrowserView)

// 特性
public:
	CSilverMiniBrowserDoc* GetDocument() const;

// 操作
public:
	afx_msg void OnBrowserBack();
	afx_msg void OnBrowserForward();
	afx_msg void OnBrowserHome();
	afx_msg void OnBrowserHistory();

// 重写
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual void OnInitialUpdate(); // 构造后第一次调用

// 实现
public:
	virtual ~CSilverMiniBrowserView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // SilverMiniBrowserView.cpp 中的调试版本
inline CSilverMiniBrowserDoc* CSilverMiniBrowserView::GetDocument() const
   { return reinterpret_cast<CSilverMiniBrowserDoc*>(m_pDocument); }
#endif

