# PlaneWar · SDL2 飞机大战

2024 年 C++ 课程大作业：使用 C++ 与 SDL2 编写的 480×960 竖版飞行射击小游戏。当前版本的战机、敌机和子弹全部通过 `SDL_RenderFillRect` 以几何图形绘制，不依赖外部图片。

## 功能特性

- 键盘 `W/A/S/D` 或方向键移动，也可用鼠标拖动战机
- 自动连发：默认每 0.25 秒发射 4 颗子弹
- 两种敌机：小型敌机 50×50，命中 8 次击毁，+20 分；大型敌机 80×80，命中 32 次击毁，+30 分
- 右上角分数条显示当前 1000 分周期内的进度，生存每 0.3 秒自动 +1 分
- `Esc` 暂停/继续，并在控制台输出当前得分
- 难度随分数动态提升：敌机速度、敌机生成间隔、子弹发射间隔按指数曲线变化
- 玩家与敌机碰撞后游戏结束，控制台输出最终得分

## 操作方式

| 操作 | 按键 |
| --- | --- |
| 移动战机 | `W` `A` `S` `D` 或方向键 |
| 鼠标跟随 | 移动鼠标 |
| 发射子弹 | 自动发射 |
| 暂停 / 继续 | `Esc` |
| 退出 | 关闭窗口 |

## 构建与运行

### Visual Studio 2022

1. 安装 Visual Studio 2022，并勾选“使用 C++ 的桌面开发”工作负载。
2. 打开 `PlaneWar.sln`，选择 `x64` 平台。
3. 生成解决方案并运行。生成后事件会自动把 `bin` 目录下的 SDL2 运行库复制到输出目录。

依赖已随仓库放在 `third_party/`：SDL2 2.0.8（实际使用）与 SDL2_ttf 2.0.15（原工程保留的链接项，当前代码未调用 TTF 接口）。

## 项目结构

```text
PlaneWar/
├─ PlaneWar.sln
├─ PlaneWar.vcxproj
├─ PlaneWar.vcxproj.filters
├─ src/PlaneWar.cpp        # 游戏全部源码
├─ res/                    # 原工程素材（当前版本未使用）
├─ bin/                    # 运行所需的 SDL2 DLL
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

## 说明

- 源码来自 2024 年 C++ 课程大作业，原工程位于 `飞机大战/project/ConsoleApplication1`；`CPLANE` 是更早的 C 语言 / Code::Blocks 原型，未放入本仓库。
- `res/` 中的三张 PNG 是当时准备的素材，最终版改为纯几何图形绘制；`SDL2_image.dll`、`SDL2_ttf.dll`、`libfreetype-6.dll` 同为原开发环境保留的运行库。
- 代码中的 `MAX_ENEMY*_COUNT`、`MAX_BULLET_COUNT` 数值很大，是静态数组的上限声明，并非实际同屏数量。
