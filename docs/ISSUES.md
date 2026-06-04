# 问题记录 (ISSUES)

> 踩坑知识库。遇到错误、解决后追加到这里。**编号递增，永不复用**。
> 维护规则：每个问题 = 一个 `### 问题 #N` 章节。

---

## 问题 #4：DockControlBar 触发 winfrm2.cpp 断言（项目重建）
- **日期**：2026-06-04
- **现象**：程序运行时弹出 `Debug Assertion Failed!`，文件 `winfrm2.cpp` 第 92 / 99 行
- **背景**：在 MFC Application（Office 风格）模板基础上加 `CDialogBar`，调 `DockControlBar` 时崩溃
- **根本原因**：VS 2022 MFC Application 模板默认生成"Office / VS 2005 风格"代码，使用 **CMFCToolBar / CMFCMenuBar / CFrameWndEx**（MFC Feature Pack），与传统的 **CDialogBar / CToolBar / CFrameWnd**（经典 MFC）**两套 API 互不兼容**。我们想用传统的 `CDialogBar` 配合 `DockControlBar` 嵌入到 Feature Pack 项目中，导致一堆隐性冲突。
- **尝试过的修复**（都失败）：
  - 改 STYLE `WS_POPUP` → `WS_CHILD`（有效解决先前的 `bardlg.cpp:39`）
  - 删除 EXSTYLE `WS_EX_TOOLWINDOW`（部分有效）
  - 把第 4 个参数从 `IDD_BROWSER_BAR` 改为 `0`（部分有效）
  - 调整 `EnableDocking` 调用顺序
- **最终方案**（决策 D-007）：**重建项目**，选 **MFC Standard** 风格（不是 Office / VS 2005）
  - 新项目用传统 API：`CToolBar` / `CStatusBar` / `CDialogBar` / `CFrameWnd`
  - 这三者都是 `CControlBar` 派生，互相兼容
  - 代码量从 800+ 行降到 ~200 行
- **教训**：
  - **MFC 有两套并行的 API**（Feature Pack vs 经典），混用是灾难
  - 模板选错一次，后面所有"打补丁"都是给自己挖坑
  - **不要怕重建**——第一次选错的成本，比一辈子维护错项目的成本低
- **关联**：[DECISIONS.md § D-007](DECISIONS.md)

---

## 问题 #3：CHtmlView 加载现代网站弹出脚本错误
- **日期**：2026-06-04
- **现象**：访问 `https://www.bing.com` 时弹出 "PerformanceObserver 未定义" 错误对话框
- **原因**：
  - `CHtmlView` 内部使用 **Trident 引擎**（IE11 时代，2013 年停止更新）
  - 现代网站普遍使用 ES6+、`PerformanceObserver`、`fetch`、`Promise` 等 API
  - 这些 API 在 Trident 中均未实现
- **结论**：在 CHtmlView 框架下**无法真正修复**（需要更换浏览器引擎，违反作业要求）
- **最终方案**：默认主页改为 `https://example.com`（或类似纯静态页）—— 真正避开现代 JS，从源头解决
- **已否决方案**：`SetSilent(TRUE)` —— 只是压制弹窗，没有真正解决问题
- **教训**：
  - CHtmlView ≠ 现代浏览器，是 IE 11 的"壳"
  - 测试网址要选简单的，不能用现代大型网站
  - 区分"产品 bug"和"上游限制"
  - **不是所有"解决方案"都能真正解决问题**，有时只能"绕开"或"压制"——承认这一点很重要
- **相关代码**：`SilverMiniBrowserView.cpp:OnInitialUpdate`

---

## 问题 #2：项目模板默认带 IDE 风格停靠窗口
- **日期**：2026-06-04
- **现象**：程序运行后出现 4 个标签页（类视图/文件视图/输出/属性），浏览器区域被挤到很小
- **原因**：VS 2022 的 MFC 应用程序模板默认带 VS 2005 风格的 IDE 界面
- **解决方案**：清理 `MainFrm.h` 和 `MainFrm.cpp` 中的相关代码
- **教训**：VS 模板自动生成的代码不是都需要的，要根据作业要求裁剪

---

## 问题 #1：CHtmlView::Navigate2 重载不匹配
- **日期**：2026-06-04
- **错误信息**：`"CHtmlView::Navigate2": 没有重载函数可以转换所有参数类型`
- **原因**：`CHtmlView::Navigate2` 有多个重载，第 2 个参数是 `DWORD`（整数），而 `nullptr` 只能转换为指针类型，不能转换为整数
- **解决方案**：
  - ❌ 错误写法：`Navigate2(_T("http://..."), nullptr, nullptr);`
  - ✅ 正确写法：`Navigate2(_T("http://..."), 0, NULL);`
- **教训**：调用重载函数时，`nullptr` 不等同于 `0`，遇到整数形参要用 `0` 或显式类型转换
- **相关代码**：`SilverMiniBrowserView.cpp:56`

## 问题 #5：链式 include 依赖（添加地址栏时遇到）
- **日期**：2026-06-04
- **现象**：在 `MainFrm.cpp` 中使用 `CSilverMiniBrowserView*` 时报 7 个编译错误：
  - "缺少类型说明符 - 假定为 int..."
  - "未定义标识符 CSilverMiniBrowserView"
  - "应输入 ;"
  - "语法错误: 缺少 ; 在 * 的前面"
- **原因**：C++ 编译器**逐文件编译**，每个 `.cpp` 只看自己包含的头文件。`MainFrm.cpp` 只 `#include "MainFrm.h"`，不知道 `CSilverMiniBrowserView` 这个类的存在。
- **解决方案**：
  - 在 `MainFrm.cpp` 顶部加 `#include "SilverMiniBrowserView.h"`
  - 同时 `SilverMiniBrowserView.h` 缺 `#include "SilverMiniBrowserDoc.h"`（因为用了 `GetDocument()` 返回 `CSilverMiniBrowserDoc*`）
- **链式关系**：
  ```
  MainFrm.cpp
    └── MainFrm.h
    └── SilverMiniBrowserView.h
          └── SilverMiniBrowserDoc.h
  ```
- **教训**：
  - **C++ 不是 Java/Python**——一个文件用了什么类，就必须显式 include 它的头文件
  - **头文件的"传递性 include"不可靠**——不要因为 `A.h` 包含了 `B.h` 就以为 `A.h` 的使用者能自动看到 `B.h`
  - 编译错误**成串出现**是 C++ 编译器的特点，**第一个错误才是关键**，后面都是级联反应
- **相关代码**：`MainFrm.cpp:9`、`SilverMiniBrowserView.h:6`

## 问题 #6：CStdioFile::WriteString 不自动加换行
- **日期**：2026-06-04
- **现象**：第一次 SaveHistory 后，`history.txt` 里所有 URL 拼成一长串：
  ```
  https://cn.bing.com/identity/idtokenv2https://cn.bing.com/fd/auth/signin/v2?...https://bing.com/http://www.example.com/
  ```
- **原因**：
  - MFC 的 `CStdioFile::WriteString(LPCTSTR)` 写字符串**原样输出**，不附加任何终止符
  - `CFile::typeText` 标志**不会**做 `\n` ↔ `\r\n` 转换，那是 `CArchive` 的事
  - 我（Claude）最初给的代码 `file.WriteString(m_strHistory.GetNext(pos))` 没拼换行
- **解决方案**：
  ```cpp
  CString line = m_strHistory.GetNext(pos) + _T("\n");
  file.WriteString(line);
  ```
  - 写时拼 `\n`，读时 `ReadString` 会自动去掉行尾所有空白字符
- **教训**：
  - `WriteString` 和 `fputs` 行为一致 —— 写什么是什么，不帮你加 `\n`
  - 对比 `fprintf` / `std::ofstream << ...` / `Console.WriteLine`，它们**会**自动加换行，容易混淆
  - 跨平台要 CRLF 时手动拼 `\r\n`，或用 `CArchive`（会自动处理）
- **相关代码**：`SilverMiniBrowserView.cpp:SaveHistory`

## 问题 #7：CHtmlView::OnBeforeNavigate2 真实签名（vs 我最初给的错版）
- **日期**：2026-06-04
- **现象**：按 Claude 最初给的签名写实现，编译报 2 个错误：
  - "无法用 LPCTSTR 初始化 CByteArray& 类型的引用"
  - "LPBYTE* 类型的实参与 LPCTSTR 类型的形参不兼容"
- **原因**：
  - Claude 最初给的签名（**错**）：
    ```cpp
    LPCTSTR lpszURL, DWORD nFlags, LPCTSTR lpszTargetFrameName,
    LPCTSTR lpszHeaders, LPBYTE* ppIIDArr, LPBOOL pbCancel
    ```
  - MFC `CHtmlView::OnBeforeNavigate2` **真实**签名：
    ```cpp
    LPCTSTR lpszURL, DWORD nFlags, LPCTSTR lpszTargetFrameName,
    CByteArray& baPostedData, LPCTSTR lpszHeaders, BOOL* pbCancel
    ```
  - 第 4 个参数是 `CByteArray& baPostedData`（包装 POST 数据），不是 `LPBYTE* ppIIDArr`
  - `LPBOOL` 也应该用 `BOOL*`（虽然 typedef 兼容，但标准是 BOOL*）
- **解决方案**：改 .h 声明 + .cpp 实现 + 基类调用都按真实签名
- **教训**：
  - 这是 **IDispatch 底层 `DWebBrowserEvents2::BeforeNavigate2` 原始签名**（`VARIANT* PostData` / `LPBYTE* ppIIDArr`）和 **MFC 包装签名**（`CByteArray&`）的区别
  - 看到博客/MFC 老资料时容易拿老版本签名来用
  - 以后改 `CHtmlView` 派生类的虚函数，**先查 VS 当前版本的 afxhtml.h**
- **相关代码**：`SilverMiniBrowserView.h:OnBeforeNavigate2`、`SilverMiniBrowserView.cpp:OnBeforeNavigate2`

## 问题 #8：CStringList 加载用 AddHead 还是 AddTail（反直觉）
- **日期**：2026-06-04
- **现象**：用 `AddHead` 读文件后，最旧的 URL 跑到了链表头
- **原因**：
  - 文件第 1 行是 `m_strHistory` 的 head（最新）
  - 按行读 + 每次 AddHead，**最后**读到的会变成 head（最旧）——顺序反转了
- **解决方案**：用 `AddTail`，保持最新在 head
  ```cpp
  while (file.ReadString(line))
      m_strHistory.AddTail(line);   // ✓
  ```
- **教训**：
  - 这种"反向加载"的伪逻辑容易绕晕
  - SaveHistory 写 head→tail 顺序（最新写第 1 行）
  - LoadHistory 用 AddTail 让"最新在 head" 的不变量保持
  - 写代码前先在纸上推一遍"读 3 行后链表是什么样"
- **相关代码**：`SilverMiniBrowserView.cpp:LoadHistory`

---

## 文档维护说明

新问题模板：

```markdown
## 问题 #N：[一句话标题]
- **日期**：YYYY-MM-DD
- **现象**：看到什么/报什么错
- **原因**：为什么
- **解决方案**：怎么修（可多方案）
- **教训**：以后怎么避免
- **相关代码**：文件名:行号
```
