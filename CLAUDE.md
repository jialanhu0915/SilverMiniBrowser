# CLAUDE.md - SilverMiniBrowser 项目规范

> 本文件是给 Claude (AI 助手) 看的项目规范文档，用于在新对话中快速理解项目结构、编码规范和文档索引。
> 最后更新：2026-06-04

---

## 1. 项目信息

### 1.1 项目目标
基于 HTTP 协议使用 `CHtmlView` 类实现一个具有 Web 浏览器功能的应用程序（学校作业）。

### 1.2 功能要求
1. **浏览网页** —— 在地址栏输入网址，回车打开网页或本地 HTML 文件
2. **前进 / 后退** —— 按钮控制 `GoForward()` / `GoBack()`
3. **返回主页** —— 按钮调用 `GoHome()` 回到主页
4. **历史记录** —— 保存最近浏览的网页（**至少 4 个**），可通过菜单查看

### 1.3 技术栈
| 项 | 值 |
|---|---|
| 平台 | Windows (MFC) |
| IDE | Visual Studio 2022 |
| 框架 | MFC (Microsoft Foundation Classes) |
| 视图基类 | `CHtmlView` |
| 字符集 | Unicode |
| 项目类型 | SDI (单文档) |
| **项目样式** | **MFC Standard**（重建后，详见 [DECISIONS.md § D-007](DECISIONS.md)） |

### 1.4 重要约束
- `CHtmlView` 内部使用 **Trident 引擎**（IE11 时代），不支持现代 JavaScript API
- 演示时建议用 `https://example.com` 这类静态页面，避免现代大网站
- **必须选 MFC Standard 风格**，不要选 Office / VS 2005（否则会与经典 API 冲突，详见 [ISSUES.md § 问题 #4](ISSUES.md)）

---

## 2. 文档结构

```
SilverMiniBrowser/
├── CLAUDE.md          ← 本文件（项目规范）
└── docs/              ← 项目记录
    ├── PROGRESS.md    ← 进度日志（按日期倒序）
    ├── ISSUES.md      ← 问题记录（踩坑知识库）
    ├── DECISIONS.md   ← 决策记录（为什么这样做）
    └── TODO.md        ← 待办事项
```

**维护规则**：
- 每次完成功能 → 追加到 `PROGRESS.md`
- 遇到错误并解决 → 追加到 `ISSUES.md`
- 做了关键选择 → 追加到 `DECISIONS.md`
- 想到新待办 → 追加到 `TODO.md`

---

## 3. 编码规范

### 3.1 注释规范：使用 Doxygen

#### 文件头注释（必须）
```cpp
/**
 * @file   FileName.h
 * @brief  一句话说明这个文件的作用
 * @author 作者名
 * @date   YYYY-MM-DD
 */
```

#### 类注释（必须）
```cpp
/**
 * @class  CClassName
 * @brief  这个类干什么的
 * @details 详细说明（可选）
 */
class CClassName : public CBase
{
```

#### 函数注释（公共函数必须）
```cpp
/**
 * @brief  函数功能简述
 * @param  param1 参数1的说明
 * @param  param2 参数2的说明
 * @return 返回值说明
 * @note   注意事项（可选）
 * @see    相关函数（可选）
 * @todo   还没做完的事（可选）
 */
int DoSomething(int param1, int param2);
```

#### 常用 Doxygen 标签速查
| 标签 | 用途 |
|---|---|
| `@file` | 文件注释 |
| `@brief` | 一句话简述 |
| `@details` | 详细说明 |
| `@author` | 作者 |
| `@date` | 日期 |
| `@param` | 参数 |
| `@return` | 返回值 |
| `@note` | 注意事项 |
| `@warning` | 警告 |
| `@bug` | 已知 bug |
| `@todo` | 待办 |
| `@see` | 参考 |

### 3.2 命名规范
- 类名：`C` + 大驼峰（`CMainFrame`、`CSilverMiniBrowserView`）
- 成员变量：`m_` + 大驼峰（`m_wndToolBar`、`m_strHistory`）
- 局部变量：小驼峰（`strUrl`、`nIndex`）
- 常量：全大写 + 下划线（`MAX_HISTORY`）

### 3.3 编码风格
- 缩进：Tab（VS 默认）
- 大括号：Allman 风格（左大括号单独一行）
- 行宽：尽量不超过 100 字符

---

## 4. 关键文件索引

| 文件 | 作用 |
|---|---|
| `SilverMiniBrowser/SilverMiniBrowserView.h/.cpp` | 浏览器视图（`CHtmlView` 子类），核心逻辑 |
| `SilverMiniBrowser/MainFrm.h/.cpp` | 主窗口框架，工具栏/菜单/地址栏 |
| `SilverMiniBrowser/SilverMiniBrowser.cpp` | 应用程序入口 |
| `SilverMiniBrowser/SilverMiniBrowserDoc.cpp` | 文档类（浏览器用不到，但模板生成） |
| `SilverMiniBrowser/Resource.h` | 资源 ID 定义 |
| `SilverMiniBrowser/SilverMiniBrowser.rc` | 资源文件（菜单、工具栏、对话框） |
| `SilverMiniBrowser/framework.h` | 预编译头，包含 `<afxhtml.h>` 等 |

---

## 5. 学习笔记

> 记录 MFC 相关知识点的学习心得。

### 5.1 CHtmlView 常用方法
- `Navigate2(LPCTSTR url, ...)` —— 打开指定 URL
- `GoBack()` —— 后退
- `GoForward()` —— 前进
- `GoHome()` —— 回到主页
- `SetHomePage(LPCTSTR url)` —— 设置主页
- `SetSilent(BOOL bSilent)` —— 是否静默（不弹脚本错误）
- `Refresh()` / `Stop()` —— 刷新/停止
- `GetLocationURL()` —— 获取当前 URL
- `GetLocationName()` —— 获取当前网页标题

### 5.2 CHtmlView 常用重写
- `OnBeforeNavigate2(...)` —— **跳转前**触发，可用于记录历史
- `OnNavigateComplete2(...)` —— 跳转完成后触发
- `OnTitleChange(LPCTSTR lpszTitle)` —— 网页标题变化
- `OnProgressChange(...)` —— 加载进度
