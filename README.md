# LocalHostCreater

**本地 HTTP 服务器创建器** —— Qt 6 Widgets 写的极简静态服务器 GUI。

选目录、填端口、点「创建」，浏览器自动打开预览。适合前端本地调试、静态站快速预览、网页小游戏联调。

![界面](docs/screenshot_main.png)

---

## 特性

| | |
|---|---|
| **两种模式** | `localhost` 模式 / 自定义 `127.x.x.x` 回环 IP 模式 |
| **零依赖静态托管** | 纯 `QTcpServer` 实现，无第三方库，html / js / css / img 直接托管 |
| **严格 IP 校验** | 只接受 `127.x.x.x`，自动拒绝 `127.0.0.0` / `127.255.255.255` |
| **不卡死** | 停止服务即时响应，连接用完即断，不堆积 |
| **一键预览** | 启动后自动调起浏览器打开访问地址 |
| **安全退出** | 服务运行中关窗口会二次确认 |
| **高 DPI** | Qt6 矢量渲染，125% / 150% / 200% 下文字锐利不虚 |

## 系统要求

| | |
|---|---|
| **框架** | Qt 6 Widgets + Network（`msvc2022_64` 或 `mingw_64` 套件） |
| **系统** | Windows 10 / 11 |
| **依赖** | core / gui / widgets / network —— 无第三方库 |

## 构建

### CMake（推荐）

```powershell
.\build.ps1
```

`build.ps1` 通过 `toolchain.ps1` 自动定位工具链，**不含任何硬编码路径**：

- **Qt** —— `QT_ROOT_DIR` 环境变量 → 常见安装路径 → 递归搜索 `Qt6Config.cmake`
- **MSVC + Windows SDK** —— 扫描 Visual Studio 安装目录
- **CMake / Ninja** —— `CMAKE_EXE` / `NINJA_EXE` → 常见路径 → Qt 自带工具

> 脚本**不调用 `vcvarsall.bat`**（它会 shell out 到 `reg.exe`，在受限环境下直接失败），
> 而是手工拼装 `INCLUDE` / `LIB` / `PATH`。

指定 Qt 套件：

```powershell
$env:QT_ROOT_DIR = 'C:\Qt\6.12.0\msvc2022_64'
.\build.ps1
```

手工等价命令：

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release `
      -DCMAKE_PREFIX_PATH="C:/Qt/6.12.0/msvc2022_64"
cmake --build build
```

### qmake（Qt Creator）

仓库里保留了 `LocalHostCreater.pro`，用 Qt Creator 直接打开即可。
`.pro` 已同时兼容 Qt 5（C++11）与 Qt 6（C++17）。

## 使用

1. 选模式：**localhost 形式** 或 **IP 地址形式**
2. 填端口（默认范围 1–65535，非法端口直接提示）
3. 「浏览」选一个静态资源根目录
4. 点「创建」—— 服务启动后自动打开浏览器
5. 再点一次「创建」即停止服务

### 两种模式的区别

| 模式 | 监听地址 | 用途 |
|---|---|---|
| localhost 形式 | `127.0.0.1:<端口>` | 日常本地预览 |
| IP 地址形式 | `127.x.x.x:<端口>` | 同时开多个回环地址，测多实例 / 多端口场景 |

> 只允许 `127.x.x.x` 段内的地址 —— 这是回环段，不会把服务暴露到局域网。

## 目录结构

```
LocalHostCreater/
├── CMakeLists.txt        CMake 构建（Qt6 Widgets + Network）
├── LocalHostCreater.pro  qmake 工程（兼容 Qt5 / Qt6）
├── build.ps1             构建脚本（自动定位工具链）
├── toolchain.ps1         Qt / MSVC / SDK / CMake / Ninja 探测
├── main.cpp              程序入口
├── mainwindow.{h,cpp}    主窗口逻辑（TCP 服务、IP 校验、样式）
├── mainwindow.ui         界面布局
├── SECURITY.md
└── docs/
    └── screenshot_main.png
```

## 实现要点

- **静态服务**：`QTcpServer` + `QTcpSocket`，自己解析请求行、拼 HTTP 响应
- **首页约定**：请求 `/` 时返回 `index.html`
- **IP 校验**：`QHostAddress` 解析后判断 `IPv4Protocol` 且以 `127.` 开头
- **样式**：QSS 内联在 `initWinUI3Style()` 里，圆角 + WinUI3 风格配色

## 许可

MIT License —— 见 [LICENSE](LICENSE)。

Copyright (c) 2026 Slexion
