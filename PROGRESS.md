# 项目进度 · 2026-12-23

**阶段 1 通过引擎自动验收。** 试剑庭可通过开发环境运行。已验证 UE 编译、自动移动、模拟键鼠和离屏渲染。尚未发布独立包。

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

## 继续开发的第一件事

按 AGENTS.md 阅读工程记录并核对 git status。继续阶段 2，在不影响中轴移动路线的位置放置可重置的训练假人，优先验证训练刀的轻击、伤害去重和画面反馈，再做连招与防御。保留现有移动回归。
