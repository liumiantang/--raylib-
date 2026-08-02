# 路径规划可视化系统 (Pathfinding Visualization System)

基于 **A\*** 和 **DFS** 的栅格地图路径规划可视化系统，使用 **raylib** 渲染框架，是数据结构与C语言程序设计的课程综合实践项目。

## 功能特性

- **栅格地图建模**：支持障碍物、空地、出口等多种栅格类型，文件读写
- **DFS 搜索演示**：深度优先搜索过程实时可视化
- **A\* 路径规划**：曼哈顿启发函数，实时展示 open/closed list
- **交互编辑**：鼠标点击/拖拽编辑地图，缩放平移
- **信息面板**：显示路径步数、总代价、搜索节点数、规划耗时

## 项目结构

```
pathfinding/
├── main.c            # 主入口，窗口和事件循环
├── map.c/h           # 栅格地图数据结构与文件读写
├── astar.c/h         # A* 路径规划算法
├── dfs.c/h           # DFS 搜索算法
├── visualizer.c/h    # raylib 渲染与交互
├── danger_field.c/h  # 危险区域/拥堵区扩展
├── maps/             # 地图文件 (.txt)
├── CMakeLists.txt    # CMake 构建配置
└── .vscode/          # VS Code 配置（IntelliSense + 构建任务）
```

---

## raylib 开发环境说明

本项目在 **Windows 11** 上开发，使用 **MSYS2 UCRT64** 环境编译运行。

### 环境组成

| 组件 | 版本/来源 | 说明 |
|------|-----------|------|
| **操作系统** | Windows 11 (x64) | — |
| **编译器** | GCC (MSYS2 UCRT64) | C17 标准，路径 `C:/msys2/ucrt64/bin/gcc.exe` |
| **构建系统** | CMake 3.12+ | 使用 "Unix Makefiles" 生成器 |
| **Make** | MSYS2 make | 路径 `C:/msys2/usr/bin/make.exe` |
| **图形库** | raylib | 通过 MSYS2 pacman 安装 |
| **编辑器** | VS Code | 配置了 IntelliSense 和构建任务 |

### 搭建开发环境（从零开始）

#### 1. 安装 MSYS2

从 https://www.msys2.org/ 下载安装，然后打开 **UCRT64** 终端。

#### 2. 安装编译工具链

```bash
pacman -Syu
pacman -S mingw-w64-ucrt-x86_64-gcc
pacman -S mingw-w64-ucrt-x86_64-cmake
pacman -S make
```

#### 3. 安装 raylib

```bash
pacman -S mingw-w64-ucrt-x86_64-raylib
```

#### 4. 配置 VS Code（可选）

推荐的 VS Code 扩展：
- **C/C++** (Microsoft)
- **CMake Tools** (Microsoft)

项目的 `.vscode/` 目录已包含 IntelliSense 配置和构建任务，直接使用即可。

### 三种构建方式

#### 方式一：命令行（推荐）

```bash
cd pathfinding
cmake -S . -B build -G "Unix Makefiles" -DCMAKE_MAKE_PROGRAM=C:/msys2/usr/bin/make.exe
cmake --build build
./build/game.exe
```

#### 方式二：VS Code 构建任务

在 VS Code 中打开 `pathfinding/` 文件夹，按 `Ctrl+Shift+B` 选择 **"Build & Run"** 即可一键编译运行。

#### 方式三：一键命令

```bash
cd pathfinding && cmake -S . -B build -G "Unix Makefiles" -DCMAKE_MAKE_PROGRAM=C:/msys2/usr/bin/make.exe && cmake --build build && ./build/game.exe
```

### 运行依赖

编译后的 `game.exe` 需要 `libraylib.dll`（raylib 动态链接库）在同一目录下。MSYS2 安装 raylib 后，DLL 位于：

```
C:/msys2/ucrt64/bin/libraylib.dll
```

CMake 构建时会自动将其复制到 `build/` 目录。

---

## 使用说明

### 地图格式

地图文件为纯文本 `.txt`，每行数字代表一行栅格：

```
0 0 1 0 0
0 0 1 0 0
0 0 0 0 0
0 1 1 1 0
0 0 0 0 2
```

| 数字 | 类型 | 说明 |
|------|------|------|
| 0 | 空地 | 正常通行 |
| 1 | 障碍物 | 不可通行 |
| 2 | 出口 | 目标点 |

### 操作说明

| 操作 | 说明 |
|------|------|
| 鼠标左键 | 放置障碍物 |
| 鼠标右键 | 清除为草地 |
| 按键 S + 点击 | 设置起点 |
| 按键 E + 点击 | 设置终点 |
| 按键 A | 执行 A* 路径规划 |
| 按键 D | 执行 DFS 搜索演示 |
| 滚轮 | 缩放地图 |
| 拖拽 | 平移地图 |

---

## 课程对应

本项目对应数据结构课程实践：

| 实践 | 对应内容 |
|------|----------|
| 实践三 图搜索 | 隐式图 + DFS 搜索演示 |
| 实践四 启发式搜索 | A* 路径规划（曼哈顿启发函数） |
| 实践一/二 文件/树 | 地图文件读写 |

---

## 设计约束

- 算法代码与渲染代码分离（`map.c` / `astar.c` / `dfs.c` 不依赖 raylib）
- 不做局部窗口路径修正，采用手动重规划
- 仅使用曼哈顿距离作为启发函数
- 详细设计文档见 `FINAL_PROJECT_PLAN.md`
