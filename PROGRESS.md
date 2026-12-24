# 项目进度 · 2026-12-24

**第 4 阶段「守护灵核心系统」的核心目标已通过本机自动验收。** 阶段 0 至 3 已验收。0.4.0 默认进入第一关幽灯旧巷，当前只开发这一关。正式 Demo 尚未完成。

| 项目 | 位置或状态 |
|---|---|
| 项目根目录 | `E:\codex\2026-12-23\new-chat-2\outputs\ProjectLingQi` |
| 试玩 | [直接启动](PlayLingQi.cmd) 或 [独立程序](Packaging/20261224-154314-237/Windows/ProjectLingQi.exe)，同级 outputs 下有 LingQi-0.4.0-Win64.zip |
| 开发入口 | ProjectLingQi.uproject、StartLingQi.cmd、Tools/LingQi.ps1 |
| 目标引擎 | UE 5.7.4，`E:\EpicGames\UE_5.7`，已验证 |
| 启动器 | `E:\EpicGames\Launcher\Portal\Binaries\Win64\EpicGamesLauncher.exe`，已安装并启动过 |
| 编译工具 | VS 2022 Community 17.14.47，`E:\VS2022\Community`。MSVC 14.44 与 Windows SDK 10.0.26100.0 可编译 x64 测试程序 |
| 版本管理 | 工程目录内本地 Git，main，LFS 本地启用，无远端。外部同名空目录未用 |
| 当前依赖 | 本机开发环境可用，编译与运行均不需要再次安装或更改系统设置 |

## 一、当前项目进度

玩家能召唤、收回玄戟，玄戟能跟随、攻击和协助击杀。第一关可单人或人灵共战通关。首领与地图提前做了可玩原型，后面阶段仍有独立的验收目标。

## 二、本次实际完成

- ✅ 已实现并验证。Q 召唤和收回，灵力消耗、恢复与耗尽处理，安全落点和随行，自动进攻与 E 指令，未召唤时的灵戟局部攻击，基础同屏镜头。
- ✅ 已实现并验证。幽灯门、老街、石阶、山顶古槐，两种亡灵和原创蛇灵首领，战败重试、封印和重开。改用分段角色网格、布料与金属材质。九种声音通过引擎播放状态检查。
- ❌ 尚未实现。第二名守护灵、换控、合击、融合、契约成长与跨进程存档。

## 三、主要文件

| 文件或目录 | 职责 |
|---|---|
| Source/ProjectLingQi/Guardian | 玄戟、空位检查、随行、攻击和模型演出 |
| Source/ProjectLingQi/AI/LQSerpent.cpp | 独立蛇灵、地面预警、突袭与命中 |
| Source/ProjectLingQi/Characters、World | 人物、镜头、街道、古槐和碰撞 |
| Source/ProjectLingQi/Audio、AudioSource、Content/LingQi | 音效触发、源文件、UE 音效与材质 |
| Source/ProjectLingQi/Tests、Tools | 自动输入、构建、打包和实机片段导出 |

## 四、编译与测试结果

执行 `python Tools/verify.py --compiler both`、`Tools/LingQi.ps1 Build`、`Tools/LingQi.ps1 Package`、`python Tools/MakePlayable.py 20261224-154314-237`。离线检查每种编译器 26 项通过。UE 编辑器和独立包各通过五组测试，压缩包校验与解压后共战通关通过。见 [验收报告](TEST_REPORT.md)。

## 五、本次修复

修复 UE 统一编译下的同名符号、门后封锁挡镜头、仅召出武器后 Q 延迟响应、环境材质回退。音效导入时启用命令行音频，验证声音文件能载入。

## 六、仍存在的问题

角色使用原创分段原型，衣甲与武器可能穿插。第一关按三场单敌人战斗推进，缺少群战与完整叙事。已验证自动按键与离屏画面，实体键鼠、扬声器和长时性能未验收。详见 [问题清单](KNOWN_ISSUES.md)。

## 七、现在可以体验

穿过幽灯门，击败执刃亡灵和引魂术士，沿 80 级台阶到达封槐台。缚虺将军正面有护甲，半血后蛇袭提速。通关方式为清除三个封锁后进入树下金色阵纹按 F。

## 八、游戏启动

双击上表的启动脚本或解压后运行 PlayWindowed.cmd。WASD 移动，鼠标左右键轻重击，空格闪避，Q 召唤或收回，E 下达攻击指令或只召唤武器。详见 [试玩说明](Docs/PlayGuide.md)。

## 九、下一阶段与继续开发的第一件事

阶段 5 继续限定在幽灯旧巷。先把玄戟的表现和决策拆分，接入可操控 Pawn 与控制权移交，补未操控方的 AI 接管和镜头过渡。验收时连续多次切换，验证双方生命、灵力、锁定和控制上下文持续有效，确保不会卡键或失去控制。之后再推进第二名守护灵、同步攻击、合击与融合，保留阶段 4 可运行包。

## 十、需要用户提供的内容

目前无需额外权限或素材。
