# 元素实验室

Qt 6 与 C++17 编写的 Windows 二维像素粒子沙盒。程序在 480×300 元胞网格上运行 17 种元素和 12 条反应规则，包含自由沙盒、12 个实验任务、元素与反应图鉴以及本地进度存档；界面文本与提示均为简体中文。

## 游戏截图

| 自由沙盒 | 实验任务列表 |
| :---: | :---: |
| <img src="docs/screenshots/sandbox.png" width="400" alt="自由沙盒"> | <img src="docs/screenshots/missions.png" width="400" alt="实验任务列表"> |
| **任务挑战** | **通关结算** |
| <img src="docs/screenshots/mission-play.png" width="400" alt="任务挑战"> | <img src="docs/screenshots/result.png" width="400" alt="通关结算"> |
| **元素图鉴** | **反应图鉴** |
| <img src="docs/screenshots/codex-elements.png" width="400" alt="元素图鉴"> | <img src="docs/screenshots/codex-reactions.png" width="400" alt="反应图鉴"> |

## 功能

- 自由沙盒：17 种元素与橡皮；暂停/继续、0.5×/1×/2× 速度、1–12 级笔刷、20 步撤销、清空确认；内置 4 组示例场景（火山喷发、山间瀑布、冰湖、森林）；支持 `.elab` 场景打开与保存、960×600 PNG 导出。
- 实验任务：12 个关卡按三列四行展示，记录最佳用时与 1–3 星评级；关卡只开放指定元素，画笔只能写入空白元胞，右键擦除禁用；目标进度随模拟实时更新，通关后可重试、进入下一关或返回列表。
- 图鉴与发现：17 张元素卡展示图标、类别、简介和相关反应；12 张反应卡在首次触发时点亮并写入存档，未发现时显示“？？？”。
- 状态面板与音效：沙盒右侧显示当前元素说明、相关反应、FPS、粒子数、反应发现进度与指针处元素；5 个短音效（选择、发现、成功、爆炸、警告）可通过顶栏按钮开关。

## 元素与反应

17 种元素：沙、土、灰烬、种子、水、油、酸、熔岩、蒸汽、烟、火、木、石、冰、玻璃、炸药、植物；橡皮为工具，不在元素列表中。

| 编号 | 反应 | 触发与结果 |
| --- | --- | --- |
| 01 | 水 + 火 → 蒸汽 | 火在 8 邻域接触水，水变为蒸汽、火熄灭 |
| 02 | 水 + 熔岩 → 石头 + 蒸汽 | 熔岩四邻域遇水凝固为石头，水变为蒸汽 |
| 03 | 火 + 可燃物 → 燃烧 | 火按不同概率点燃木、油、植物或种子 |
| 04 | 熔岩 + 可燃物 → 燃烧 | 熔岩按概率引燃木、油、植物或种子 |
| 05 | 炸药爆炸 | 引信燃尽后以 9 格半径爆炸，并连锁引爆其他炸药 |
| 06 | 熔岩 + 沙 → 玻璃 | 熔岩四邻域中的沙以 0.10 概率变为玻璃 |
| 07 | 熔岩 + 冰 → 水 | 熔岩四邻域中的冰融化为水 |
| 08 | 火 + 冰 → 水 | 火四邻域或冰邻接火时，冰融化为水 |
| 09 | 酸液腐蚀 | 酸在 8 邻域溶解沙、土、灰、木、植物、种子、冰、石，自身可能被消耗 |
| 10 | 种子遇水萌发 | 种子四邻域有水时以 0.035 概率变为植物 |
| 11 | 植物吸水生长 | 植物吸收邻水，以 0.02 概率将水变为植物 |
| 12 | 蒸汽凝结成水 | 蒸汽寿命耗尽后凝结为水 |

## 实验关卡

| 序号 | 关卡 | 通关目标 | 可用元素 | 三星 / 二星时限（秒） |
| --- | --- | --- | --- | --- |
| 01 | 引水入池 | 蓄水池中的水 ≥ 800 | 水 | 15 / 35 |
| 02 | 扑灭篝火 | 触发水 + 火 ≥ 3 次，且火焰全部熄灭 | 水 | 15 / 35 |
| 03 | 熔岩成岩 | 触发水 + 熔岩 ≥ 80 次，且熔岩区石头 ≥ 80 | 水 | 15 / 40 |
| 04 | 玻璃工坊 | 烧制出的玻璃 ≥ 60 | 沙 | 20 / 45 |
| 05 | 酸的蚀刻 | 实验石砖区域的石头 = 0 | 酸 | 20 / 45 |
| 06 | 播种春天 | 生长出的植物 ≥ 120 | 种子 | 20 / 45 |
| 07 | 定向爆破 | 石板区域残留石头 ≤ 60 | 炸药、火 | 20 / 45 |
| 08 | 融冰化水 | 冰全部融化，且得到的水 ≥ 80 | 火 | 20 / 45 |
| 09 | 蒸汽循环 | 触发水 + 火 ≥ 40 次，且蒸汽凝结 ≥ 40 次 | 火 | 20 / 45 |
| 10 | 油浮于水 | 上层油 ≥ 300，底层水 ≥ 300 | 水、油 | 25 / 50 |
| 11 | 灰烬花园 | 灰烬 ≥ 60，且植物 ≥ 80 | 火、种子 | 30 / 70 |
| 12 | 元素大师 | 一场实验中发现至少 5 种不同反应 | 全部元素 | 45 / 120 |

## 操作

| 输入 | 作用 |
| --- | --- |
| 鼠标左键 | 放置当前元素；任务模式只写入空白元胞 |
| 鼠标右键 | 擦除元素，仅沙盒模式有效 |
| 鼠标滚轮 | 调整笔刷半径（1–12） |
| 数字键 1–9 | 选择元素列表第 1–9 项 |
| 空格 | 暂停 / 继续模拟 |
| R | 重置当前关卡（任务模式） |
| Ctrl+Z | 撤销上一步（沙盒模式，最多 20 步） |
| Ctrl+S / Ctrl+O | 保存 / 打开 `.elab` 场景（沙盒模式） |
| 顶栏 ? 按钮 | 查看操作与快捷键说明 |

## 实现

工程分为 core、app、ui 三层，核心层不依赖界面控件，规则测试可在无窗口环境下运行。

- 模拟核心：`Simulation` 维护 480×300 个 `Cell`（类型、寿命及保留字段）和等长标记数组。每帧分两个阶段扫描：先自底向上更新粉末、液体、酸、熔岩等元素，再自顶向下更新火、烟、蒸汽；每行按帧号奇偶交替方向，`swapCells` 同时标记交换两端，使每个元胞每帧至多处理一次。随机数由 32 位 xorshift 生成，重置后序列一致。
- 元素行为：`Behavior` 抽象基类定义 `update(Simulation&, int, int, Cell&)`，`PowderBehavior`、`SeedBehavior`、`LiquidBehavior`、`AcidBehavior`、`LavaBehavior`、`GasBehavior`、`FireBehavior`、`StaticBehavior`、`PlantBehavior`、`TntBehavior` 十个派生类实现移动、相变、燃烧、腐蚀、生长和爆炸；`Simulation` 按元素编号分派。行为类在修改元胞时调用 `noteReaction`，累计反应次数，并将首次发现写入事件队列。
- 关卡与数据：关卡存放在 `resources/levels.json`，由 `SceneOp` 初始布局和 `Goal` 列表描述；目标判定支持全图计数、区域计数、反应次数和不同反应种数等 6 种类型。`.elab` 文件为 JSON 外壳加游程编码（`runs` 为类型与数量的成对数组），加载前校验格式、画布尺寸、类型范围、游程配对和总格数。用户进度保存在 `%APPDATA%\ElementLab\ElementLab\profile.json`，包含已发现反应、各关星级与最佳用时、音效开关。
- 界面与渲染：使用 Qt 6 Widgets 自绘按钮、面板、对话框、星级和画布边框。`CanvasWidget` 把元胞网格写入 `QImage`，按元素基色叠加四档明暗，并为火焰、熔岩、酸和点燃的炸药生成加色发光层，再放大为 960×600 绘制；暂停标记、笔刷圆环和爆炸震动也在画布中绘制。字体 PingFang SC、STHupo、Bahnschrift 已打包进资源，缺失时回退到系统字体。
- 依赖：Qt6::Core、Qt6::Gui、Qt6::Widgets、Qt6::Multimedia；C++17 与 CMake，无第三方库。

## 目录结构

```text
.
├── CMakeLists.txt
├── README.md
├── docs/
│   └── screenshots/        # README 展示的 6 张游戏截图
├── resources/
│   ├── app.rc
│   ├── levels.json
│   ├── fonts/              # PingFangSC-Medium.otf、PingFangSC-Semibold.otf、STHUPO.TTF、bahnschrift.ttf
│   ├── icons/
│   │   ├── app.ico
│   │   ├── logo.png
│   │   └── elements/       # 17 种元素与橡皮，共 18 张 PNG
│   ├── images/
│   │   └── background.png
│   └── sounds/             # select、discover、success、explosion、warn，5 个 WAV
├── src/
│   ├── main.cpp
│   ├── core/               # Element、Simulation、Behaviors、Level
│   ├── app/                # LevelRepository、ProfileStore、SceneCodec、ScenePresets、SoundPlayer
│   └── ui/                 # Theme、GameWidgets、CanvasWidget、各页面与对话框
└── tests/
    └── core_tests.cpp
```

## 构建与运行

环境要求：Windows 10/11，Qt 6.11.2（MinGW 64-bit），CMake 3.21 及以上，支持 C++17 的编译器。已在 Qt Creator 20.0.1 的 Desktop Qt 6.11.2 MinGW 64-bit 套件下验证。

Qt Creator：打开根目录的 `CMakeLists.txt`，选择上述套件，配置后构建并运行 `ElementLab`；`ElementLabTests` 为测试目标。

命令行（以下为 Qt 安装在 `E:\Qt` 时的 Git Bash 命令，其他位置需替换 PATH 与 `CMAKE_PREFIX_PATH` 中的路径）：

```bash
export PATH="/e/Qt/Tools/mingw1310_64/bin:/e/Qt/6.11.2/mingw_64/bin:/e/Qt/Tools/CMake_64/bin:/e/Qt/Tools/Ninja:$PATH"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=E:/Qt/6.11.2/mingw_64
cmake --build build
./build/ElementLabTests.exe
./build/ElementLab.exe
```

系统 PATH 中存在其他版本 MinGW 时，需确保 Qt 自带的 MinGW 13.1 与 Qt bin 目录排在其前面，避免链接到旧版 g++。

## 测试

`ElementLabTests` 共 30 项检查：1 项 12 关数据装载、11 项元素规则检查、6 项场景保存/读取及异常输入拒绝、12 项关卡脚本化可玩性验证。正常运行时末行输出 `30 checks, 0 failures`，退出码为 0。
