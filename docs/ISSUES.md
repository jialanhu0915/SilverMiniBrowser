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
