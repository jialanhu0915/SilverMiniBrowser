# Architecture

Brief overview of the project's structure and the MFC patterns used.

## Project Structure

```
SilverMiniBrowser/
├── docs/                              # Documentation
│   ├── ARCHITECTURE.md                # This file
│   ├── PROGRESS.md                    # Development log
│   ├── ISSUES.md                      # Pitfalls / lessons learned
│   ├── DECISIONS.md                   # Design decisions
│   └── TODO.md                        # Task list
│
└── SilverMiniBrowser/                 # Visual Studio project
    ├── MainFrm.{h,cpp}                # Main frame: toolbar, address bar
    ├── SilverMiniBrowserView.{h,cpp}  # Browser view: navigation, history
    ├── HistoryDlg.{h,cpp}             # History dialog (CDialog + CListBox)
    ├── SilverMiniBrowser.{h,cpp}      # App class
    ├── SilverMiniBrowserDoc.{h,cpp}   # Document class
    ├── Resource.h / .rc               # Resources (toolbar, dialogs, IDs)
    ├── framework.h / pch.h            # Precompiled headers
    ├── SilverMiniBrowser.vcxproj      # MSBuild project
    └── res/                           # Icons, toolbar bitmap
```

## Key Files

| File | Purpose |
|---|---|
| `MainFrm.cpp` | Creates the toolbar (4 browser buttons) and address bar. `OnBrowserSearch` reads URL from `IDC_EDIT_URL` and calls `View::Navigate2`. |
| `SilverMiniBrowserView.cpp` | Core browser logic. `OnBeforeNavigate2` records history. `OnBrowserHistory` opens the history dialog. `LoadHistory` / `SaveHistory` read/write `history.txt`. |
| `HistoryDlg.cpp` | Modal dialog showing the URL list. Double-click or button-click → calls `View::Navigate2`. |
| `SilverMiniBrowser.rc` | All resources: toolbar bitmap, dialog templates (`IDD_ABOUTBOX`, `IDR_MAINFRAME` for the address bar, `IDD_HISTORY` for the history dialog). |

## Class Hierarchy

```
CFrameWnd                  (MFC, classic — not CFrameWndEx)
└── CMainFrame
    └── CHtmlView (via CSingleDocTemplate)
        └── CSilverMiniBrowserView
            ├── m_strHistory       CStringList (head = latest)
            └── OnBeforeNavigate2  override → records URL

CDialog                    (MFC)
└── CHistoryDlg
    ├── m_pView          CSilverMiniBrowserView*
    └── m_lstHistory     CListBox (SubclassDlgItem)
```

## Data Flow

```
Navigate2(url)
   ↓
OnBeforeNavigate2(url)         ← virtual override
   ↓
m_strHistory: Find → RemoveAt → AddHead   (dedup + LRU)
while (size > 100) RemoveTail              (cap)
   ↓
On app exit:  destructor → SaveHistory() → history.txt
On app start: OnInitialUpdate → LoadHistory() → m_strHistory

User clicks "History" toolbar button
   ↓
OnBrowserHistory()
   ↓
CHistoryDlg dlg(this); dlg.DoModal();
   ↓
OnInitDialog: SubclassDlgItem(ListBox) + fill from m_strHistory
OnDblclk / OnClick: NavigateToSelected() → View->Navigate2(url) + EndDialog
```

## MFC Patterns Used

### 1. Override virtual functions (not message-mapped)
`OnBeforeNavigate2` is a virtual function on `CHtmlView`, not a window message. No `ON_WM_xxx` macro; just declare `virtual` in the header and override.

### 2. Subclass a dialog control
In `CHistoryDlg::OnInitDialog`:
```cpp
m_lstHistory.SubclassDlgItem(IDC_LIST_HISTORY, this);
```
Binds a `CListBox` member to a dialog control. Must be called in `OnInitDialog`, not the constructor.

### 3. Persist data to file
`CStdioFile::ReadString` / `WriteString` for plain-text line-by-line IO. **Note: `WriteString` does not auto-add `\n` — concatenate it manually.**

### 4. Use CStringList for ordered history
Head = most recent. For dedup-and-promote:
```cpp
POSITION pos = m_strHistory.Find(url);
if (pos != NULL) m_strHistory.RemoveAt(pos);
m_strHistory.AddHead(url);
```
For load (from file where line 1 = head): use `AddTail` to keep order.

## Coding Conventions

- **Indent**: Tab (VS default)
- **Braces**: Allman style (left brace on its own line)
- **Line width**: ~100 chars
- **Naming**:
  - Classes: `C` + PascalCase (`CMainFrame`, `CHistoryDlg`)
  - Member variables: `m_` + camelCase (`m_strHistory`, `m_lstHistory`)
  - Local variables: camelCase (`strUrl`, `nSel`)
  - Constants: `UPPER_SNAKE_CASE` (`MAX_HISTORY`)
- **Comments**: Doxygen style — `@file`, `@brief`, `@param`, `@return`
- **File encoding**: UTF-16 LE for `.rc`; UTF-8 (with BOM) for `.cpp` / `.h`
