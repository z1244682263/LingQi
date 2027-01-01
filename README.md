# 灵契 · ProjectLingQi

原创 Windows 单机第三人称动作 RPG。当前版本以第一关「幽灯旧巷」开场。完整需求见 [项目原文](PROJECT_BRIEF.md)，本轮结果见 [进度](PROGRESS.md) 和 [测试报告](TEST_REPORT.md)。

## 第一关试玩

![第一关实机流程](ArtReview/FirstRoute/route.jpg)

在 Windows 上安装 Git LFS、UE 5.7、Visual Studio 2022 C++ 工具链与 Windows SDK。使用有仓库访问权限的账号克隆项目。

```powershell
git lfs install
git clone https://github.com/z1244682263/ProjectLingQi.git
cd ProjectLingQi
git lfs pull
.\StartLingQi.cmd
```

仓库包含源码和美术资产。独立包、编译缓存和本地存档不随仓库分发。已有本地独立包的开发机可用 [PlayLingQi.cmd](PlayLingQi.cmd) 启动。

标题页按回车开始。Q 召唤、Z 换控、R 合击、X 融合。Esc 暂停和手动存档，Tab 查看羁绊。未召唤时 E 可单独召出灵戟。跟随金色指引穿过大门，击败两波共三名亡灵，登阶后向灵槐树前进约 15 米，迎战缚虺将军，进入古槐下的金色阵纹按 F。封印后按 T 挑战阎烈，胜利按 F 签约镇岳。详见 [试玩说明](Docs/PlayGuide.md)。带参数 `-LingQiTraining` 启动可回到旧试剑庭。原 0.3.0 试剑庭和 0.3.1 单人版已保留。

## 从源码启动

当前电脑已安装 UE 5.7.4、VS 2022 与 Windows SDK。如需在新电脑部署，参考 [环境记录](Docs/ENVIRONMENT.md) 与 [Epic 安装指引](https://dev.epicgames.com/documentation/en-us/unreal-engine/install-unreal-engine)。

1. 打开本工程所在文件夹，确认没有已运行的同一游戏实例。
2. 在本目录双击 `StartLingQi.cmd`。它先调用项目构建脚本，构建通过后以 1280×720 窗口启动开发版。首次加载需等待着色器编译。关闭 UE 窗口后再重新构建。没有独立发行包时需要安装引擎。
3. 若要查看源码和编辑场景，使用下方 `Editor` 命令。地图使用引擎自带 Entry 作为空底图，进入 Play 时才生成幽灯旧巷或训练庭院。编辑器静止视图可能为空。不要直接修改引擎地图。

## 键位与可选训练场

| 输入 | 设计动作 |
|---|---|
| WASD | 按镜头朝向移动，支持斜向 |
| 移动鼠标 | 转动越肩镜头 |
| 按住左 Shift 并移动 | 跑动，视野略微放宽 |
| C | 落地后跳跃 |
| 空格 | 沿输入方向翻滚，无方向时向镜头后方撤步 |
| 左键 / 右键 | 轻击 / 重击。连按四次左键，或左、左、右打出终结击 |
| 中键 / 滚轮 | 锁定或解锁 / 切换训练目标 |
| Q | 召唤或收回当前守护灵，消耗灵力 |
| 1 / 2 / Tab | 玄戟 / 镇岳 / 守护灵管理 |
| Z / R / X | 换控 / 40 共鸣合击 / 满共鸣融合 |
| Esc | 打开暂停菜单和设置 |
| E | 在场时下达裂魂斩指令，待命时只召出灵戟 |
| F | 树下封印、结算重开。训练场中距假人 3.2 米内引招一次。预警将满时按左 Ctrl 或空格 |
| 左 Ctrl | 按住正面格挡，命中前 0.17 秒内起手可弹反 |
| T / Y / U | 主线 T 进入已解锁的试炼。训练场中分别是近战 / 远程 / 重甲单人挑战，开场自动锁定 |
| Alt + F4 | 关闭独立游戏窗口 |

在试剑庭按中键锁定右前方假人，按 W 走到约一臂距离后松开，轻击。连招按约 0.35 秒间隔输入下一次按键，长按不连发。假人被击倒 3 秒后复位。解锁后从中轴面朝门洞直行。左侧用助跑跳过矮栏，右侧步行登上五级台阶，沿中轴跑向远墙并向墙闪避。最后贴墙旋转视角，检查弹簧臂是否缩回。已通过引擎内模拟输入，实体键鼠手感待体验。训练刀与假人为程序生成的占位模型。按键名在 `Config/DefaultInput.ini`，速度和镜头参数在 `Config/DefaultGame.ini`。编辑配置后重启。

## 开发命令

建议使用 VS 2022 17.14，安装 C++ 游戏与桌面开发、MSVC v143 和 Windows SDK。本轮使用的版本见 [环境记录](Docs/ENVIRONMENT.md)。[Epic 的 UE 5.7 工具链说明](https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine?application_version=5.7) 可用于新机器核对。

从工程根目录打开 PowerShell 7 执行下列独立命令。若使用系统 Windows PowerShell 5.1，按 `powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File .\Tools\LingQi.ps1 Check` 调用，只影响本次进程。自定义引擎目录可用 `-EngineRoot` 指向包含 Engine 的文件夹。

```powershell
python .\Tools\verify.py
.\Tools\LingQi.ps1 Check
.\Tools\LingQi.ps1 Generate
.\Tools\LingQi.ps1 Build
.\Tools\LingQi.ps1 Smoke
.\Tools\LingQi.ps1 Play
.\Tools\LingQi.ps1 Editor
.\Tools\LingQi.ps1 Package
```

- `verify.py` 使用 Python 3.11 和 MSVC 或 GCC 验证配置、移动规则与关卡几何，不加载 UE。可用 `--compiler both` 进行双编译器回归。
- `Check` 核对 VS、SDK、引擎文件与基础资源。`Generate` 生成可选 VS 工程文件。`Build` 编译 Win64 Development Editor，限制同时执行的编译动作数为 2。
- `Smoke` 构建后以无渲染模式分别运行移动、战斗、对战、单人通关、人灵共战、换控协同、试炼契约和菜单存档测试。`Play` 和 `Editor` 先尝试构建再打开游戏或编辑器。日志见 `Saved/Logs`。
- `Package` 将先构建并验证引擎内测试，随后调用 [RunUAT BuildCookRun](https://dev.epicgames.com/documentation/en-us/unreal-engine/build-operations-cooking-packaging-deploying-and-running-projects-in-unreal-engine) 烹饪并归档 Win64 Development 版本到 `Packaging/<时间戳>`，复测内部游戏二进制。随后可单独运行归档入口检查图形回归。PlayLingQi.cmd 固定到本轮通过验证的版本，后续发布时更新路径。转移游戏时保留 Engine、ProjectLingQi 和入口文件。
- Git 仅在本地管理。新增大型模型、资产或音频前确认 `git lfs status`。不要提交 Saved、编译产物和引擎缓存。

## 项目导航

[接手规则](AGENTS.md) · [玩法设计](GAME_DESIGN.md) · [技术设计](TECHNICAL_DESIGN.md) · [开发计划](DEVELOPMENT_PLAN.md) · [资源清单](ASSET_REQUIREMENTS.md) · [问题跟踪](KNOWN_ISSUES.md) · [变更记录](CHANGELOG.md)
