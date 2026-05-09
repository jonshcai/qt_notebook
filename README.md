# MyNoteBook - Qt 记事本

基于 Qt Widgets 开发的轻量级文本编辑器（记事本），支持文件的打开、编辑、保存，以及编码切换和字体缩放等功能。

## 功能特性

- **文件操作**：打开、保存、关闭文件
- **编码支持**：通过下拉框切换文本编码格式（如 UTF-8、GBK 等）
- **字体缩放**：Ctrl+滚轮 或 Ctrl+Shift+/- 放大/缩小字体
- **快捷键**：Ctrl+O 打开文件、Ctrl+S 保存文件
- **光标定位**：状态栏实时显示当前行号和列号
- **行高亮**：编辑时当前行以浅灰色高亮显示
- **关闭确认**：关闭时弹出提示框，询问是否保存修改

## 构建方式

本项目使用 Qt 5（Widgets 模块），需要安装 Qt 开发环境。

```bash
# 使用 Qt Creator 打开 .pro 文件即可构建
# 或者命令行构建：
qmake 71-noteBook-zoom-Fileter.pro
make
```

## 快捷键

| 快捷键 | 功能 |
|--------|------|
| Ctrl+O | 打开文件 |
| Ctrl+S | 保存文件 |
| Ctrl+Shift+= | 放大字体 |
| Ctrl+Shift+- | 缩小字体 |
| Ctrl+滚轮 | 缩放字体 |

## 项目结构

```
├── main.cpp              # 程序入口
├── widget.h / widget.cpp # 主窗口逻辑
├── widget.ui             # 界面布局文件
├── res.qrc               # 资源文件
├── icon/                 # 图标资源
└── 71-noteBook-zoom-Fileter.pro  # Qt 工程文件
```
