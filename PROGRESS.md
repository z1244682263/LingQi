# 项目进度 · 2026-12-23

**阶段 2 已通过训练场验收。** 已编译、运行并测试 Win64 独立开发包。入口为 `Packaging/20261223-213942-362/Windows/ProjectLingQi.exe`。这是单机训练原型。

| 项目 | 位置或状态 |
|---|---|
| 项目根目录 | `E:\codex\2026-12-23\new-chat-2\outputs\ProjectLingQi` |
| 入口 | `ProjectLingQi.uproject`、`StartLingQi.cmd`、`Tools\LingQi.ps1` |
| 目标引擎 | UE 5.7.4，`E:\EpicGames\UE_5.7`，已验证 |
| 启动器 | `E:\EpicGames\Launcher\Portal\Binaries\Win64\EpicGamesLauncher.exe`，已安装并启动过 |
| 编译工具 | VS 2022 Community 17.14.47，`E:\VS2022\Community`。MSVC 14.44 与 Windows SDK 10.0.26100.0 可编译 x64 测试程序 |
| 版本管理 | 工程目录内本地 Git，main，LFS 本地启用，无远端。外部同名空目录未用 |
| 当前依赖 | 本机开发环境可用，编译与运行均不需要再次安装或更改系统设置 |

## 已完成及未验证部分

- 编译并运行了 UE 工程、LQGameMode、控制器、Enhanced Input、第三人称角色、运动镜头、程序化占位外观和试剑庭。
- Entry 地图运行时生成 16 个阻挡体和基础灯光。未生成自有地图或蓝图资产。独立规则由 MSVC 与 GCC 各通过 22 项。
- 真实 UE 的无画面和 D3D12 离屏测试均通过。待体验实体键鼠、切出恢复和更复杂的地形路线。当前没有正式性能数据。见 [测试报告](TEST_REPORT.md)。

- 已有双假人、训练刀、轻重连段、体力、锁定换人、引招与防御，伤害和资源反馈由中文 HUD 展示。开发包和 UE 中移动与战斗回归均通过。灵力尚无使用场景。UE 5.7.4 开发环境无阻塞。

## 继续开发的第一件事

按 AGENTS.md 阅读工程记录并核对 git status。在试剑庭增加主动开启的近战挑战，用同一伤害组件测试追击、预警、敌我受击、胜负、复活。保留双假人练习和现有回归。
