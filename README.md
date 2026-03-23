# notepad--

一个基于 Qt6 开发的轻量级文本编辑器，界面简洁，支持中文编码，具备常用文本编辑功能。

## 界面预览

![界面截图](screenshots/界面.png)

## 功能特性

- 📂 **打开文件** —— 支持打开本地 `.txt` 文本文件
- 💾 **保存文件** —— 支持保存到指定路径，未命名文件会弹窗提示保存位置
- 🔤 **编码切换** —— 通过下拉框选择文件编码（UTF-8、GBK 等），切换后自动重新读取文件
- 🔍 **行列显示** —— 状态栏实时显示当前光标所在行号和列号
- 🖊️ **当前行高亮** —— 光标所在行自动高亮显示
- 🔡 **字体大小调整** —— 支持快捷键放大/缩小字体，默认使用楷体 12pt
- ❌ **关闭确认** —— 关闭未保存的新文件时弹出保存确认对话框

## 快捷键

| 快捷键 | 功能 |
| --- | --- |
| `Ctrl + O` | 打开文件 |
| `Ctrl + S` | 保存文件 |
| `Ctrl + Shift + =` | 增大字体 |
| `Ctrl + Shift + -` | 缩小字体 |

## 开发环境

- **框架**：Qt 6
- **语言**：C++11
- **构建工具**：qmake
- **UI 设计**：Qt Designer（`.ui` 文件）

## 项目结构

```text
notepad/
├── main.cpp            # 程序入口
├── widget.h/.cpp       # 主窗口逻辑
├── widget.ui           # 主窗口 UI 布局
├── mytextedit.h/.cpp   # 自定义 QTextEdit 组件
├── mybutton.h/.cpp     # 自定义按钮组件
├── notepad.pro         # qmake 项目文件
├── icon.qrc            # 图标资源文件
├── icon.rc             # Windows 应用图标
├── screenshots/        # 界面截图
└── icon/               # 图标素材
```

## 构建与运行

1. 使用 Qt Creator 打开 `notepad.pro`
2. 选择 Qt 6 套件（Kit）进行配置
3. 点击构建并运行，或使用命令行：

```bash
qmake notepad.pro
make
```
