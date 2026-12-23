# 项目进度 · 2026-12-23

**阶段 0 已验收，阶段 1 等待 UE 5.7 首次构建。** 当前只有源码工程和独立规则测试。没有已启动的 UE 游戏、可玩 Demo 或 Windows 独立包。

| 项目 | 位置或状态 |
|---|---|
| 项目根目录 | `E:\codex\2026-12-23\new-chat-2\outputs\ProjectLingQi` |
| 入口 | `ProjectLingQi.uproject`、`StartLingQi.cmd`、`Tools\LingQi.ps1` |
| 目标引擎 | UE 5.7，实际路径未知。建议 `E:\EpicGames\UE_5.7`，尚未检出可用安装 |
| 启动器 | `E:\EpicGames\Launcher\Portal\Binaries\Win64\EpicGamesLauncher.exe`，已安装并启动过 |
| 编译工具 | VS 2022 Community 17.14.47，`E:\VS2022\Community`。MSVC 14.44 与 Windows SDK 10.0.26100.0 可编译 x64 测试程序 |
| 版本管理 | 工程目录内本地 Git，main，LFS 本地启用，无远端。外部同名空目录未用 |
| 当前依赖 | 需本人登录 Epic、确认所需协议并完成 UE 5.7 正式版安装。大型软件安装已获同意，优先 E 盘。无需再次征求相同安装许可 |

## 已完成及未验证部分

- 已验证环境核对、完整原文校验、版本管理、VS 工具链、引擎缺失提示。完整日志与版本见 [环境记录](Docs/ENVIRONMENT.md)。
- 已实现待编译的 UE 源码包括 ProjectLingQi 模块、Game/Editor 目标、默认模式和出生点、Enhanced Input 控制器、第三人称角色、跳跃、翻滚、运动镜头、程序化占位主角和试剑庭。
- 试剑庭依赖引擎的 Entry 地图，在运行时生成 16 个可阻挡体、装饰和基础灯光。当前未创建自有 .umap 和 .uasset，未制作蓝图实例。
- 真正编译并执行的内容为 Tests/TraversalChecks.cpp 与两个共享规则头文件。双编译器独立回归均 22/22，配置检查 15 项通过，低跳速反向用例按预期失败。
- 上次 UE 构建与测试结果为 Check、Build、Smoke、Play 均在前置检查处退出 1。未进入 UBT、编辑器、物理仿真、渲染或打包。未知实际帧率。尚未开发阶段 2 以后系统。

## 继续开发的第一件事

先读 [AGENTS.md](AGENTS.md)、本页、[技术设计](TECHNICAL_DESIGN.md)、[已知问题](KNOWN_ISSUES.md)、[计划](DEVELOPMENT_PLAN.md) 和 [测试报告](TEST_REPORT.md)。核对 git status，保留现场。后续工作在当前工程继续。

1. 执行 `.\Tools\LingQi.ps1 Check`。自动查注册表、Epic 清单和常用目录。若返回未发现，确认启动器实际下载目录与完成情况，必要时用 -EngineRoot 指向含 Engine 的目录。无需重装已验证的 VS。
2. 执行 `.\Tools\LingQi.ps1 Build`。读取 Saved\Logs 中最早的有效错误，按本地 5.7 头文件修正并复编。检查引擎模板可用性及 BasicShapeMaterial 的颜色参数。
3. 执行 `.\Tools\LingQi.ps1 Smoke`，再用 `.\Tools\LingQi.ps1 Play` 开窗。逐项验收 TEST_REPORT.md 中的实体键鼠、摄像机与碰撞，记录实测结果。
4. 再跑 `python Tools/verify.py --compiler both`。只有阶段 1 通过后才进入阶段 2，先实现可配置训练刀、静止假人和一次有效挥击的伤害去重。更新报告、问题、进度和变更记录。
