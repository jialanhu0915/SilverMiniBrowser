#pragma once
#include "Resource.h"
#include "SilverMiniBrowserView.h"

class CHistoryDlg : public CDialog
{
public:
	explicit CHistoryDlg(CSilverMiniBrowserView* pView, CWnd* pParent = nullptr);
protected:
    virtual BOOL OnInitDialog();

private:
    CSilverMiniBrowserView* m_pView;
    CListBox m_lstHistory;

    afx_msg void OnDblclkListHistory();
    afx_msg void OnVisitSelected();
    void NavigateToSelected();   // 共用：取选中行 → 跳转 → 关闭
    DECLARE_MESSAGE_MAP()
};

