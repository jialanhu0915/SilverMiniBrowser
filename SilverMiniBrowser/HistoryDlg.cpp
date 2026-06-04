#include "pch.h"
#include "HistoryDlg.h"

BEGIN_MESSAGE_MAP(CHistoryDlg, CDialog)
	ON_LBN_DBLCLK(IDC_LIST_HISTORY, &CHistoryDlg::OnDblclkListHistory)
	ON_BN_CLICKED(IDC_BUTTON_REDIRECT, &CHistoryDlg::OnVisitSelected)
END_MESSAGE_MAP()

CHistoryDlg::CHistoryDlg(CSilverMiniBrowserView* pView, CWnd* pParent)
	: CDialog(IDD_HISTORY, pParent)   // 逗号开头
	, m_pView(pView)                  // 顺带把 m_pView 也初始化
{}

BOOL CHistoryDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    m_lstHistory.SubclassDlgItem(IDC_LIST_HISTORY, this);

    // 填充列表：遍历 View 的 m_strHistory（head = 最新）
    POSITION pos = m_pView->m_strHistory.GetHeadPosition();
    while (pos != NULL)
    {
        m_lstHistory.AddString(m_pView->m_strHistory.GetNext(pos));
    }
    return TRUE;
}

void CHistoryDlg::OnDblclkListHistory()
{
    NavigateToSelected();
}

void CHistoryDlg::OnVisitSelected()
{
    NavigateToSelected();
}

void CHistoryDlg::NavigateToSelected()
{
    int nSel = m_lstHistory.GetCurSel();
    if (nSel == LB_ERR) return;

    CString strUrl;
    m_lstHistory.GetText(nSel, strUrl);

    m_pView->Navigate2(strUrl, 0, NULL);
    EndDialog(IDOK);
}


