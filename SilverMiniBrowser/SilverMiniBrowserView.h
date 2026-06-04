
/**
 * @file   SilverMiniBrowserView.h
 * @brief  CSilverMiniBrowserView 类的接口（浏览器核心视图）
 * @author jialanhu
 * @date   2026-06-04
 */

#pragma once
#include "SilverMiniBrowserDoc.h"

#define MAX_HISTORY 100

/**
 * @class  CSilverMiniBrowserView
 * @brief  浏览器主视图，封装导航、历史记录、页面显示等核心逻辑
 * @details 继承自 CHtmlView；通过 OnBeforeNavigate2 捕获跳转以维护历史
 */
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
	/**
	 * @brief  浏览器即将跳转前触发，把目标 URL 写入历史（去重 + 容量控制）
	 * @details 重写 CHtmlView 的同名虚函数，由 WebBrowser 控件在导航前回调
	 * @param  lpszURL              即将跳转的 URL（指针由浏览器控制，短暂有效）
	 * @param  nFlags               导航标志（保留，暂未使用）
	 * @param  lpszTargetFrameName  目标框架名（可为 NULL）
	 * @param  baPostedData         POST 表单数据（GET 导航时为空）
	 * @param  lpszHeaders          额外的 HTTP 头（可为 NULL）
	 * @param  pbCancel             输出参数：设为 TRUE 可取消导航
	 */
	virtual void OnBeforeNavigate2(LPCTSTR lpszURL,
		DWORD nFlags,
		LPCTSTR lpszTargetFrameName,
		CByteArray& baPostedData,
		LPCTSTR lpszHeaders,
		BOOL* pbCancel);
protected:
	virtual void OnInitialUpdate(); // 构造后第一次调用

// 实现
public:
	virtual ~CSilverMiniBrowserView();
	/**
	 * @brief  从 exe 同目录的 history.txt 加载历史到 m_strHistory
	 * @note   文件不存在则静默忽略（首次启动正常）
	 */
	void LoadHistory();
	/**
	 * @brief  把 m_strHistory 写回 exe 同目录的 history.txt
	 * @details 顺序：head 在前（最新在前），tail 在后
	 */
	void SaveHistory();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

public:
	/**
	 * @brief  历史记录链表
	 * @details head = 最新访问的 URL，tail = 最早；上限 MAX_HISTORY
	 * @note   对 CHistoryDlg 公开，方便它直接遍历填充
	 */
	CStringList m_strHistory;

// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // SilverMiniBrowserView.cpp 中的调试版本
inline CSilverMiniBrowserDoc* CSilverMiniBrowserView::GetDocument() const
   { return reinterpret_cast<CSilverMiniBrowserDoc*>(m_pDocument); }
#endif

