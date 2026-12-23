# PlaneWar

**2024 年 C++ 课程设计 · SDL2 竖版飞机大战**

一款使用 C++ 与 SDL2 从零实现的 480×960 竖版飞行射击游戏。战机、敌机、子弹和分数条全部由 `SDL_RenderFillRect` 实时绘制，不依赖外部图片素材。

**当前版本：1.0.0** ｜ [下载 Windows 预编译版](https://github.com/22ABLE22/PlaneWar/releases/tag/v1.0.0) ｜ [更新日志](CHANGELOG.md)

## 快速开始

### 直接运行（Windows x64）

仓库已附带 MinGW-w64 编译的 `bin/PlaneWar.exe`，`bin/SDL2.dll` 已放在同一目录。进入 `bin` 双击 `PlaneWar.exe` 即可开始游戏，不需要安装 Visual Studio。

### 从源码构建

**MinGW-w64（推荐，无需 VS）**

需要 `g++` 8.1 或更高版本，并确保已加入 `PATH`。在仓库根目录运行：

```bat
build-mingw.bat
```

脚本会使用 `third_party/SDL2-2.30.3-mingw` 中自带的 SDL2 头文件和导入库，生成 `bin\PlaneWar.exe`。

**Visual Studio 2022（可选）**

1. 安装 Visual Studio 2022，并勾选“使用 C++ 的桌面开发”工作负载。
2. 打开 `PlaneWar.sln`，选择 `x64` 平台。
3. 生成解决方案并运行；生成后事件会自动把 `bin` 下的 DLL 复制到输出目录。

## 操作方式

| 操作 | 按键 |
| --- | --- |
| 移动战机 | `W` `A` `S` `D` 或方向键 |
| 鼠标跟随 | 移动鼠标 |
| 发射子弹 | 自动发射 |
| 暂停 / 继续 | `Esc` |
| 退出 | 关闭窗口 |

## 玩法与设计

- 480×960 竖版画面，固定时间步长驱动敌机生成、子弹发射和分数更新
- 两种敌机：小型敌机 50×50，命中 8 次击毁，+20 分；大型敌机 80×80，命中 32 次击毁，+30 分
- 自动连发：默认每 0.25 秒发射 4 颗子弹
- 右上角分数条显示当前 1000 分周期内的进度，生存每 0.3 秒自动 +1 分
- 难度随分数动态提升：敌机速度、敌机生成间隔、子弹发射间隔按指数曲线变化
- 玩家与敌机碰撞后游戏结束，控制台输出最终得分

## 项目结构

```text
PlaneWar/
├─ PlaneWar.sln
├─ PlaneWar.vcxproj
├─ PlaneWar.vcxproj.filters
├─ build-mingw.bat         # MinGW-w64 一键构建脚本
├─ src/PlaneWar.cpp        # 游戏全部源码
├─ res/                    # 原工程素材（当前版本未使用）
├─ bin/                    # 预编译 exe 与 SDL2 运行库
└─ third_party/            # SDL2 / SDL2_ttf 头文件与导入库
```

## 关键代码

| 位置 | 说明 |
| --- | --- |
| `src/PlaneWar.cpp:110` | `drawPlayer()`：用矩形拼出玩家战机 |
| `src/PlaneWar.cpp:175` / `:210` | `drawEnemies1()` / `drawEnemies2()`：两种敌机的绘制 |
| `src/PlaneWar.cpp:325` | `handleInput()`：键盘与鼠标输入 |
| `src/PlaneWar.cpp:371` | `checkCollision()`：AABB 矩形碰撞检测 |
| `src/PlaneWar.cpp:375` | `main()`：初始化、游戏主循环与状态更新 |
| `src/PlaneWar.cpp:585-589` | 随分数变化的难度曲线公式 |

难度曲线核心逻辑：

```cpp
ENEMY1_SPEED = -35.00 * exp(-0.05 * (score / 1000)) + 40.00;
ENEMY1_INTERVAL_SEC = 0.40 * exp(-0.30 * (score / 1000)) + 0.20;
ENEMY2_SPEED = -7.00 * exp(-0.05 * (score / 1000)) + 10.00;
ENEMY2_INTERVAL_SEC = 5.00 * exp(-0.10 * (score / 1000)) + 5.00;
BULLET_FIRE_INTERVAL_SEC = 0.20 * exp(-0.30 * (score / 1000)) + 0.05;
```

## 依赖与兼容性

- **源码**：标准 C++17 + SDL2，不依赖 MFC、.NET 或 Visual Studio 专有 API。
- **构建**：MinGW-w64 或 Visual Studio 2022 均可；VS2022 只是 `.sln` 工程的可选构建方式，不是运行依赖。
- **运行**：预编译版为 Windows x64，已静态链接 libgcc、libstdc++、libwinpthread，只需要同目录的 `SDL2.dll`，不需要安装 Visual Studio 运行库。
- **VS 构建注意**：VS 工程默认使用 `/MD` 动态运行库，若自行用 VS 构建并分发，目标机器可能需要 VC++ 2015-2022 Redistributable。

## 版本历史

- **1.0.0**（2026-12-23）：首次公开发布，包含完整源码、VS2022 工程、MinGW 构建脚本和 Windows x64 预编译版。

## 说明

- 源码来自 2024 年 C++ 课程大作业，原工程位于 `飞机大战/project/ConsoleApplication1`；`CPLANE` 是更早的 C 语言 / Code::Blocks 原型，未放入本仓库。
- `res/` 中的三张 PNG 是当时准备的素材，最终版改为纯几何图形绘制；`SDL2_image.dll`、`SDL2_ttf.dll`、`libfreetype-6.dll` 同为原开发环境保留的运行库。
- 代码中的 `MAX_ENEMY*_COUNT`、`MAX_BULLET_COUNT` 数值很大，是静态数组的上限声明，并非实际同屏数量。
