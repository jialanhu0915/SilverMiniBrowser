# 待办事项 (TODO)

> 按优先级分组。完成时把 `[ ]` 改成 `[x]`，并去 [PROGRESS.md](PROGRESS.md) 追加完成记录。
> **当前状态**：工具栏 ✅、地址栏 ✅ 完成；历史记录实现中（设计 v4 已定，详见 [DECISIONS.md § D-008](DECISIONS.md)）

---

## ✅ 阶段 0：重建项目（已完成）

- [x] **备份** CLAUDE.md 和 docs/ 到项目外的位置
- [x] **删除** 旧项目（`SilverMiniBrowser.slnx` 和 `SilverMiniBrowser/` 文件夹）
- [x] **重新创建** MFC 应用程序（MFC Standard 风格 + CHtmlView）
- [x] **恢复** CLAUDE.md 和 docs/ 到新项目根目录
- [x] **首次编译运行** F7 + F5，确认浏览器能打开默认页面
- [x] **验证项目样式**：`MainFrm.h` 中是 `CFrameWnd`/`CToolBar`/`CDialogBar`（经典 MFC），不是 Feature Pack

---

## 优先级 P0（必须 - 作业要求的功能）

### 工具栏（用经典 CToolBar，不再用 CDialogBar）
- [x] 在工具栏添加 4 个按钮：后退 / 前进 / 主页 / 历史
- [x] 写 4 个 `ON_COMMAND` 消息处理函数
- [x] 在 View 类实现 4 个对应方法（`GoBack` / `GoForward` / `GoHome` / 显示历史）

### 地址栏（用 Edit Control + Search 按钮）
- [x] 在 `IDR_MAINFRAME` 对话框里加 Edit Control + Search 按钮
- [x] 用 `SubclassDlgItem` 接管控件
- [x] 点击 Search 按钮调用 `Navigate2()`
- [ ] **待优化**：每次跳转后同步更新地址栏内容（当前是单向输入，没显示当前 URL）

### 历史记录（新设计 v4：对话框 + 持久化）
- [ ] 在 View 类加 `CStringList m_strHistory` 成员（上限 100）
- [ ] 重写 `OnBeforeNavigate2()`，把 URL 加入历史（去重）
- [ ] 新建 `CHistoryDlg` 类（CDialog 子类 + CListBox 控件）
- [ ] "历史"按钮弹出 CHistoryDlg 对话框
- [ ] 持久化：实现 `LoadHistory` / `SaveHistory`（exe 同目录 `history.txt`）
- [ ] 接入 `OnInitialUpdate` 调 Load，析构函数调 Save
- **设计决策**：用对话框（CListBox 动态列表）替代 v1 的弹出菜单（手动 ID 范围）→ [DECISIONS.md § D-008](DECISIONS.md)

---

## 优先级 P1（最好有 - 提升代码质量）

- [ ] 完善所有代码的 Doxygen 注释
- [ ] 清理无关的 MFC 模板代码
- [ ] 错误处理：找不到 URL、超时等

## 优先级 P2（可选 - 锦上添花）

- [ ] 优化界面外观（图标、布局）
- [ ] 添加刷新、停止等额外按钮

---

## 文档维护说明

新增待办：

```markdown
- [ ] [具体可执行的描述]
```

完成时：

1. 把 `[ ]` 改成 `[x]`
2. 去 [PROGRESS.md](PROGRESS.md) 追加一条"✅ 完成"
3. 如果是解决某个问题，去 [ISSUES.md](ISSUES.md) 标记已解决
