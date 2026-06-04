# 进度日志 (PROGRESS)

> 按时间**倒序**记录。每完成一项工作，**追加到顶部**。
> 维护规则：完成 → 加 ✅ 条目；开始 → 加 🔄 条目。

---

## 2026-06-04

### ✅ 完成：实现历史记录功能（设计 v4 落地）
- **资源**：VS 资源视图加 `IDD_HISTORY` 对话框（含 CListBox + 按钮），`Resource.h` 加 `IDC_LIST_HISTORY`
- **代码**：新建 `HistoryDlg.h/.cpp`，实现 `CHistoryDlg`（CDialog 子类）
  - `OnInitDialog` 用 `SubclassDlgItem` 接管 ListBox，从 View 的 `m_strHistory` 填充
  - `LBN_DBLCLK` 消息：双击某行 → 跳转到该 URL → 关闭对话框
  - `BN_CLICKED` 消息：选中后点按钮 → 同上（共用 `NavigateToSelected` 辅助函数）
- **代码**：`SilverMiniBrowserView.h/.cpp` 加历史存储
  - `CStringList m_strHistory`（公开成员，上限 100，head = 最新）
  - override `OnBeforeNavigate2`：去重 + AddHead + 容量控制
  - `LoadHistory`：从 exe 同目录 `history.txt` 读（**用 AddTail 不是 AddHead**）
  - `SaveHistory`：写入 `history.txt`（**WriteString 不自动加 \n，要自己拼**）
  - `OnInitialUpdate` 末尾调 `LoadHistory`；析构调 `SaveHistory`
  - `OnBrowserHistory` 改成 `CHistoryDlg dlg(this); dlg.DoModal();`
- **验证**：F7 build 通过；F5 跑通
  - 跳多个 URL → 历史按钮弹出对话框 → ListBox 显示
  - 双击 / 点按钮都能跳转
  - 关程序 → `history.txt` 每行一个 URL
  - 重启 → 历史保留
- **踩坑**（详见 [ISSUES.md § 问题 #6](ISSUES.md)）：
  - `CHtmlView::OnBeforeNavigate2` 第 4 个参数是 `CByteArray&`，**不是 `LPBYTE*`**（我最初给的签名错了）
  - `CStdioFile::WriteString` **不自动加 `\n`**，第一版 save 出来所有 URL 拼成一坨
  - `CStringList` 加载用 `AddTail` 不是 `AddHead`（反直觉）
  - `m_strHistory` 改成 `public`（CHistoryDlg 不是派生类，访问不到 protected）
- **设计决策**：[DECISIONS.md § D-008](DECISIONS.md)

### 🔄 进行中：实现历史记录（已确定新设计 v4，未实现）
- **设计 v1 → 推翻**：原来想用 CStringList + ON_COMMAND_RANGE + 弹出菜单
  - 问题：手动注册 100 个 ID 很蠢；级联子菜单又复杂又不直观
  - 用户反馈："正常办法不应该是动态生成的列表吗？"
- **新设计 v4**（采用）：
  - 存储：`CStringList m_strHistory`，上限 100，head = 最新
  - 持久化：exe 同目录 `history.txt`，启动时 LoadHistory，析构时 SaveHistory
  - 显示：新建 `CHistoryDlg` 模态对话框 + CListBox，**双击 URL = 访问**
  - 关键改进：用对话框（动态列表）替代菜单（静态 ID），代码量更少
- **下一步**：实现 CHistoryDlg 类 + View 的 5 个方法

### ✅ 完成：添加地址栏（Edit Control + Search 按钮）
- **资源**：在 `IDR_MAINFRAME` 对话框里加 `IDC_EDIT_URL`（Edit Control）和 `IDC_BUTTON_SEARCH`（按钮）
- **代码**：`MainFrm.h` 加 `CEdit m_wndUrl` 成员和 `OnBrowserSearch()` 声明
- **代码**：`MainFrm.cpp` 消息映射加 `ON_BN_CLICKED(IDC_BUTTON_SEARCH, ...)`
- **代码**：`MainFrm.cpp::OnCreate` 用 `SubclassDlgItem` 接管 Edit Control
- **代码**：`OnBrowserSearch()` 实现：读 URL、补全协议、调 View 的 `Navigate2`
- **踩坑**：缺 `#include "SilverMiniBrowserView.h"` → 链式 include
- **测试**：输入 example.com 跳转成功；测试 cn.bing.com 触发已知脚本错误（不是 bug）
- **关联**：[ISSUES.md § 问题 #3](ISSUES.md) / [ISSUES.md § 问题 #5](ISSUES.md)

### ✅ 完成：工具栏添加 4 个浏览器按钮 + 实现
- **资源**：`Resource.h` 加 4 个 ID（ID_BROWSER_BACK 32774 ~ ID_BROWSER_HISTORY 32777）
- **资源**：`SilverMiniBrowser.rc` 工具栏加 4 个按钮（用 SEPARATOR 分隔）+ `res/Toolbar.bmp` 替换为自定义图标
- **代码**：`SilverMiniBrowserView.h` 声明 4 个 `OnBrowserXxx()` 方法
- **代码**：`SilverMiniBrowserView.cpp` 消息映射加 4 个 `ON_COMMAND`
- **代码**：4 个方法体实现（后退/前进/主页/历史）
- **代码**：清理了 `OnBrowserSearch` 的 5 个调试 AfxMessageBox 探针（注释掉）
- **验证**：F5 编译通过，按钮可点击，4 个浏览器功能正常工作
- **设计决策**：保留 ID_APP_ABOUT 按钮（关于功能有用）
- **关联**：[DECISIONS.md § D-007](DECISIONS.md)

### ✅ 完成：改默认 URL 为 example.com
- `SilverMiniBrowserView.cpp:OnInitialUpdate` 把 `http://www.bing.com` 改成 `https://example.com`
- 运行验证：成功打开 example.com，无脚本错误弹窗
- 关联：[ISSUES.md § 问题 #3](ISSUES.md) / [DECISIONS.md § D-005](DECISIONS.md)

### ✅ 完成：添加地址栏（Edit Control + Search 按钮）
- **资源**：在 `IDR_MAINFRAME` 对话框里加 `IDC_EDIT_URL`（Edit Control）和 `IDC_BUTTON_SEARCH`（按钮）
- **代码**：`MainFrm.h` 加 `CEdit m_wndUrl` 成员和 `OnBrowserSearch()` 声明
- **代码**：`MainFrm.cpp` 消息映射加 `ON_BN_CLICKED(IDC_BUTTON_SEARCH, ...)`
- **代码**：`MainFrm.cpp::OnCreate` 用 `SubclassDlgItem` 接管 Edit Control
- **代码**：`OnBrowserSearch()` 实现：读 URL、补全协议、调 View 的 `Navigate2`
- **踩坑**：缺 `#include "SilverMiniBrowserView.h"` → 链式 include
- **测试**：输入 example.com 跳转成功；测试 cn.bing.com 触发已知脚本错误（不是 bug）
- 关联：[ISSUES.md § 问题 #3](ISSUES.md)

### ✅ 完成：工具栏添加 4 个浏览器按钮 + 实现
- **资源**：`Resource.h` 加 4 个 ID（ID_BROWSER_BACK 32774 ~ ID_BROWSER_HISTORY 32777）
- **资源**：`SilverMiniBrowser.rc` 工具栏加 4 个按钮（用 SEPARATOR 分隔）
- **代码**：`SilverMiniBrowserView.h` 声明 4 个 `OnBrowserXxx()` 方法
- **代码**：`SilverMiniBrowserView.cpp` 消息映射加 4 个 `ON_COMMAND`
- **代码**：4 个方法体实现（后退/前进/主页/历史）
- **验证**：F5 编译通过，按钮可点击，4 个浏览器功能正常工作
- **设计决策**：保留 ID_APP_ABOUT 按钮（关于功能有用）
- **关联**：浏览器核心功能 P0 完成一部分

### ✅ 完成：重建项目成功（MFC Standard 风格）
- 删除了旧 Office 风格项目，重新创建为 MFC Standard
- 验证关键 API 全部是经典 MFC：
  - `CFrameWnd`（不是 `CFrameWndEx`）
  - `CToolBar` / `CReBar` / `CDialogBar` / `CStatusBar`（不是 `CMFC*`）
- 编译通过、运行成功（`x64/` 目录已生成）
- 恢复了 CLAUDE.md 和 docs/ 全部 4 个文档
- **新发现**：`MainFrm.cpp` 已经预置了 `m_wndDlgBar`，可直接利用
- 关联：[DECISIONS.md § D-007](DECISIONS.md) / [ISSUES.md § 问题 #4](ISSUES.md)

### ✅ 完成：决定重建项目（MFC Standard 风格）
- 触发：反复触发 `winfrm2.cpp` 断言（详见 [ISSUES.md § 问题 #4](ISSUES.md)）
- 决定：删掉旧项目（Office 风格），重新创建时选 MFC Standard
- 详情：[DECISIONS.md § D-007](DECISIONS.md)

### ❌ 放弃：旧项目中加工具栏按钮（CDialogBar 方案）
- 失败原因：MFC Feature Pack 项目（CMFCToolBar 等）与经典 CDialogBar 不兼容
- 已做但废弃：清理 IDE 窗口、修 nullptr 错误、改默认主页（这些思路会在新项目中重做）
- **新项目会重新做**，但代码更简单

### ✅ 完成：在 `IDD_BROWSER_BAR` 加 4 个按钮 + 4 个 ID
- 在 `Resource.h` 加了 `ID_BROWSER_BACK` / `FORWARD` / `HOME` / `HISTORY`
- 创建了 `IDD_BROWSER_BAR` 对话框模板，4 个按钮 BACK/FORWARD/HOME/HISTORY
- 教训：按钮 ID 命名要带前缀（如 `ID_BROWSER_*`），避免和 MFC 标准 ID 冲突

### ✅ 完成：选定最终方案——选老网站，不加 SetSilent
- 决定：默认主页改用更老/更简单的网站（如 `https://example.com`）
- 决定**不**使用 `SetSilent(TRUE)` —— 它是"压制"不是"解决"
- 详情：[ISSUES.md § 问题 #3](ISSUES.md) / [DECISIONS.md § D-006](DECISIONS.md)

### ✅ 完成：修改默认主页地址为 `https://www.bing.com`
- 改 `SilverMiniBrowserView.cpp:OnInitialUpdate` 中的 `Navigate2` 参数
- **测试结果**：程序启动后能成功跳转到必应首页（HTTP 302 → https）
- **发现新问题**：必应页面的 JavaScript 用到 `PerformanceObserver` 等现代 API，Trident 引擎不支持，弹出脚本错误对话框

### ✅ 完成：清理 MFC 项目自带的 IDE 风格停靠窗口
- 注释了 `MainFrm.h` 中的 4 个 include、4 个成员变量、2 个函数声明
- 注释了 `MainFrm.cpp` 中 `OnCreate` 里的 `CreateDockingWindows()` 调用及 `DockPane` 系列调用
- 注释了 `MainFrm.cpp` 中 `CreateDockingWindows()` 和 `SetDockingWindowIcons()` 函数定义
- 注释了 `OnApplicationLook` 和 `OnSettingChange` 中的 `m_wndOutput.UpdateFonts()`
- **原因**：VS 模板自动生成的 IDE 风格窗口，对浏览器作业无用且挤占显示区域
- **决定**：先**注释**而非删除，便于回滚
- **详情**：[ISSUES.md § 问题 #2](ISSUES.md)

### ✅ 完成：修复编译错误 `CHtmlView::Navigate2` 重载不匹配
- **原因**：`nullptr` 不能转换为 `DWORD` 类型
- **解决**：将第 2 个参数 `nullptr` 改为 `0`（DWORD 是整数）
- **学到**：调用重载函数时，参数类型必须和声明完全一致
- **详情**：[ISSUES.md § 问题 #1](ISSUES.md)

### ✅ 完成：在 Visual Studio 中创建 MFC 应用程序 `SilverMiniBrowser`
- **位置**：`B:\VS_Project\SilverMiniBrowser\`
- **视图基类**：`CHtmlView`
- **项目模板**：单文档 + MFC 标准 + VS 2005 风格

---

## 文档维护说明

每次有新进展，按以下模板追加（注意是**追加到顶部**）：

```markdown
### ✅ 完成：[做完了什么]
- 改了哪些文件
- 测试结果
- 关联：[其他文档路径]

### 🔄 进行中：[正在做什么]
- 计划
- 遇到的问题
```
