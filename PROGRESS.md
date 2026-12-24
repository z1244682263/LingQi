# 项目进度 · 2026-12-24

**阶段 0 至 6 的核心目标已通过本机自动验收。当前交付 0.6.1。** 仍只开发第一关。用户要求玩法、功能先行，最后重做人物与地图，因此先完成阶段 8 的菜单和存档部分。阶段 7 的正式资产和阶段 8 的最终验收尚未完成。后续每完成一个阶段就向用户报告。

| 项目 | 位置或状态 |
|---|---|
| 项目根目录 | `E:\codex\2026-12-23\new-chat-2\outputs\ProjectLingQi` |
| 试玩 | [直接启动](PlayLingQi.cmd) 或 [独立程序](Packaging/20261224-202836-642/Windows/ProjectLingQi.exe)，同级 outputs 下有 LingQi-0.6.1-Win64.zip |
| 开发入口 | ProjectLingQi.uproject、StartLingQi.cmd、Tools/LingQi.ps1 |
| 目标引擎 | UE 5.7.4，`E:\EpicGames\UE_5.7`，已验证 |
| 启动器 | `E:\EpicGames\Launcher\Portal\Binaries\Win64\EpicGamesLauncher.exe`，已安装并启动过 |
| 编译工具 | VS 2022 Community 17.14.47，`E:\VS2022\Community`。MSVC 14.44 与 Windows SDK 10.0.26100.0 可编译 x64 测试程序 |
| 版本管理 | 工程目录内本地 Git，main，LFS 本地启用，无远端。外部同名空目录未用 |
| 当前依赖 | 本机开发环境可用，编译与运行均不需要再次安装或更改系统设置 |

## 一、当前项目进度

本轮先完成人灵深度战斗，再完成阎烈试炼与镇岳契约，随后提前开发功能菜单。第一关现有通关、试炼、成长和读档流程。下一项验收为补齐战斗技能及管理功能，并验证普通窗口下的完整流程。

## 二、本次实际完成

- ✅ 阶段 5 核心验收。两名守护灵、操控切换、AI 接管、同步追击、合击、共鸣、融合、极限救主。主线镇岳需要签约，试剑庭可以直接体验满羁绊双灵。
- ✅ 阶段 6 核心验收。第一关封印后可挑战两阶段阎烈，试炼失败可重试，胜利后签约镇岳，对手成长奖励去重。沿用封槐台竞技区域。
- ✅ 阶段 8 先做的部分。标题、暂停、守护灵管理、音量、操作和画质设置、继续游戏、分段自动与手动记录、存档损坏回退。已运行打包版并检查画面。
- 🟡 待补。独立技能与武器管理、复杂战斗动作、可配置改键及普通窗口手感回归。
- ❌ 暂未做。角色和地图重建、正式动画、完整剧情、独立第三阶段和场景破坏。

## 三、主要文件

| 文件 | 本轮职责 |
|---|---|
| [人灵控制](Source/ProjectLingQi/Guardian/LQGuardianControl.cpp) | 灵体操控、主角支援、护盾、融合与救主 |
| [玩家控制器](Source/ProjectLingQi/Core/LQPlayerController.cpp) | 输入、切换目标、保留主角与镜头状态 |
| [战斗组件](Source/ProjectLingQi/Combat/LQCombatComponent.cpp) | 伤害、减伤与共鸣事件 |
| [阎烈](Source/ProjectLingQi/AI/LQWarlord.cpp) | 快攻、蓄力、巨灵召唤及红圈震击 |
| [试炼流程](Source/ProjectLingQi/Core/LQTrial.cpp) 与 [存档数据](Source/ProjectLingQi/Core/LQContract.h) | 签约、羁绊、记录、恢复与回退 |
| [菜单](Source/ProjectLingQi/Core/LQMenu.cpp) 与 [界面](Source/ProjectLingQi/UI/LQMenuHUD.cpp) | 键鼠选择、暂停、设置、守护灵与出战信息 |
| [自动测试](Source/ProjectLingQi/Tests) 与 [构建工具](Tools/LingQi.ps1) | 新增 Bond、Trial、Menu 三组验证 |
| [试玩说明](Docs/PlayGuide.md) | 操作、路线、存档点与训练入口 |

## 四、编译与测试结果

🟢 UE 5.7.4 编译、烹饪和 Win64 Development 打包通过。执行 `python Tools/verify.py --compiler both`、`Tools/LingQi.ps1 Build`、`Tools/LingQi.ps1 Package` 与 `python Tools/MakePlayable.py 20261224-202836-642`。MSVC 与 GCC 各通过 26 项离线检查。编辑器和独立包分别通过 8 组无渲染回归。独立程序通过带渲染的试炼和菜单检查。ZIP 重新解压后从根程序入口通过人灵协同和菜单测试。详见 [验收报告](TEST_REPORT.md)。

## 五、本次修复

修正守护灵自动攻击收招覆盖同步追击、窄街换控后屋檐挡镜头、切控后丢锁定和灵力耗尽未归还控制的风险。试炼验证先以静止角色触发失败，再使用翻滚、自然共鸣融合通关。读档回归覆盖一份记录失效时回退。

## 六、仍存在的问题

守护灵共用原型，视觉区分主要靠身高和灵焰。战斗目前每场一个对手，敌方巨灵为附加攻击。读档从本段起点恢复，战斗中间状态不保存。未做普通窗口长时间实测、完整鼠标点选及多硬件测试。详见 [已知问题](KNOWN_ISSUES.md)。

## 七、现在可以体验

[主线试玩](PlayLingQi.cmd) 或 [满级双灵训练](Packaging/20261224-202836-642/Windows/Training.cmd)。Q 召唤，Z 换控，R 合击，X 融合，Tab 管理守护灵，Esc 暂停。封印古槐后按 T 挑战阎烈，获胜后按 F 签约镇岳。

## 八、游戏启动

本机双击 PlayLingQi.cmd，首次进入标题页按回车。外带包完整解压后启动 PlayWindowed.cmd。无需打开 UE 编辑器。上个已验证的 0.6.0 包保留于 Packaging/20261224-202022-981，0.4.0 在 Packaging/20261224-154314-237。

## 九、下一阶段与继续开发的第一件事

继续功能优先的顺序。先在试剑庭补守护灵技能、武器与技能管理、独立动作及验证，再接入主线。随后检查菜单、普通窗口表现和控制手感。统一重做人物和地图放在功能后面。完成每一阶段后单独告知。正式资产接入后重新进行性能和完整 Demo 验收。

## 十、需要用户提供的内容

本次没有需要用户安装、登录、付款或授权的事项。
