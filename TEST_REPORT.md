## 第一关主线 · 2027-01-01

Walk-162241.log 带渲染实跑通过。第二波双敌，登顶空场后 X=14103 触发，BOSS 在 X=15300。验证重试、破甲、封印与重玩。20270101-162212-425 独立包八组通过，含试炼和菜单。

## 鼠标视角 · 2027-01-01

编辑器 20270101-154619-046、独立版 20270101-155541-481 各八组测试通过。模拟 MouseY 正负 40 得到俯仰正负 6 度。Street-ExploreCheck-20270101-155719 和 LookFinal.log 带渲染漫游测试通过，反转模式符号相反。

## 街巷与山顶 · 2027-01-01

20270101-153412-496 的八组回归通过。Street-ExploreCheck-20270101-153339 通过。Street-UHD-20270101-153309 载入 224236 个新增三角面，1872 张原始帧尺寸均为 3840×2160。预览逐帧亮度变化最大在第 195 帧水幕打开时，两部视频均核对为 24 fps 78 秒。人工抽查关键帧，未逐帧排除闪烁。

[检查记录](ArtReview/Passage.md)

## Blender 联合制作 · 2026-12-25

UE 5.7.4 编辑器编译、Street-ExploreCheck-20261225-122011 和 20261225-122040-518 八组回归通过。MRQ 日志 Street-UHD-20261225-121947。检查 1872 张 UHD 帧尺寸、两支影片时长及帧率、预览全帧亮度和每秒抽图。最大亮度变化在水幕打开的第 195 帧。未人工检查每一帧或重新打包。Blender 导出脚本检查两组顶点位置及索引通过。

[对照与运行记录](ArtReview/Heritage.md)

## 场景 E 轮 · 2026-12-25

UE 5.7.4 编译通过。Saved/Logs 中 20261225-114901-606 的八组回归全通过。Street-ExploreCheck-20261225-114842 输入测试通过，飞行停止后第 89 和 108 帧角色位置相同。VFXFilm.log 中 MRQ 用时 157.687 秒。1872 张 3840×2160 JPEG 分辨率逐帧核对，视频均为 78 秒 24 fps。已检查每秒抽帧，未人工逐帧排除闪烁。 [画面记录](ArtReview/README.md)

# 验收报告 · 2026-12-24

## 2026-12-25 · 0.7.0 第一关地图

UE 5.7.4，Win64 Development，提交 3446037。Tools/LingQi.ps1 Build 与 Package，批次 20261225-105555-783。首轮修复 C4800 及统一构建的 C4459 后编译成功。编辑器与打包程序各通过 Smoke、Combat、Duel、Level、Guardian、Bond、Trial、Menu。python Tools/MakePlayable.py 20261225-105555-783 生成 41 文件 ZIP，CRC 通过。重新解压，1280×720 离屏 -LingQiLevel -LingQiCapture 通过，日志 QC-20261225-110046-Level.log。-LingQiTour -UseFixedTimeStep -FPS=30 从引擎录制 630 帧，1600×900，21 秒，无声音，日志 QC-20261225-105625-Tour.log。取景模式隐藏角色与战斗封锁，和实际通关分开测试。未进行普通窗口长期帧率测试。

## 0.6.1 · 人灵换控、阎烈试炼、菜单存档

使用 UE 5.7.4、VS 2022、Win64 Development。阶段 5 代码 b94ef06，阶段 6 代码 2fb02e1，菜单与轮换存档 3047108。阶段 6 中间批次 20261224-202022-981 通过编辑器和打包版各 7 组。最终批次 20261224-202836-642 两端各 8 组全部通过。

| 操作或场景 | 实际结果 |
|---|---|
| `python Tools/verify.py --compiler both` | MSVC 和 GCC 各 26 项通过。离线检查不含渲染 |
| `powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File .\Tools\LingQi.ps1 Package` | UHT、UBT、Win64 烹饪和归档成功，RunUAT 返回 0 |
| Smoke、Combat、Duel、Level、Guardian | 移动、战斗、三种对决、单人关卡、守护灵过门与共战均通过 |
| Bond | 预置双灵满级，测试连续换控、镜头切回、W 移动、强力格挡、AI 跟随和近战、灵力耗尽自动回收、同步和合击、20 秒融合恢复、首领救主一次及重试通关。耗尽、满共鸣边界和致命伤由测试夹具触发 |
| Trial | 从无契约档走完整主线。签约前锁定镇岳。首次挑战故意战败，第二次翻滚躲避震击并通过实战积累共鸣融合。签约后再战，确认契约和奖励不会重复，磁盘重读镇岳 2 级 |
| Menu | 空档标题、设置改动、Tab 锁定状态、开始游戏、第一段胜利、暂停冻结世界时间、手动保存、返回标题和继续、读取手动档、用无效段号验证回退。测试使用独立槽，不修改玩家档案 |
| `python Tools/MakePlayable.py 20261224-202836-642` | ZIP 校验通过，41 文件，278710191 字节。解压后根程序独立运行 Bond 和 Menu 均通过 |
| D3D12 离屏回归 | 根程序 1920×1080 Menu 与 Trial，解压版 1280×720 Bond 与 Menu。均使用固定 60 步模拟、离屏和截图，检查退出状态与独立 PASS 标记 |

主日志在 Saved/Logs。按批次检索各端的八个子日志。另见 203304-699-MenuPackageQC、203435-258-TrialPackageQC、203501-608-BondPackageQC、203527-379-MenuPackageQC。实机帧保存于归档目录下 ProjectLingQi/Saved/Screenshots/Windows。截图与性能数据均未放入 ZIP。

### 性能抽样

Windows 11，i7-13700H，RTX 4060 Laptop，D3D12。用独立程序启动 Trial，附加 `-RenderOffscreen -ForceRes -ResX=1920 -ResY=1080 -UseFixedTimeStep -FPS=60 -ExecCmds="csvprofile frames=4800"`。原始 [性能记录](Packaging/20261224-202836-642/Windows/ProjectLingQi/Saved/Profiling/CSV/Profile%2820261224_203342%29.csv)。剔除开头 120 帧，统计余下 4680 帧。

| 指标 | 平均 | 中位数 | 95 分位 | 最大 |
|---|---:|---:|---:|---:|
| 帧耗时，毫秒 | 4.476 | 4.338 | 5.420 | 65.220 |
| 游戏线程，毫秒 | 2.026 | 1.902 | 2.501 | 59.626 |
| 渲染线程，毫秒 | 4.382 | 4.329 | 5.372 | 22.175 |
| RHI 绘制调用 | 314.253 | 299 | 429 | 462 |

12 帧超过 16.67 毫秒。此为固定步长、无窗口呈现的性能抽样，不能据此断言用户窗口下稳定 60 FPS。GPU 分项耗时未取得。第一次用启动时的 CSV 与 GPU 采集参数时，程序在渲染接口初始化前触发断言并以 3 退出。改用初始化后执行 csvprofile 成功，发布启动脚本未添加这些采集参数。

### 初次失败及修正

1. 人灵协同测试中主角命中发生在自动攻击收招，后续被过滤。允许接续同一目标的自动动作，复测触发同步和合击。
2. 首轮实机截图发现镇岳在长街横向锁敌时镜头被遮挡。将镜头限制在街巷内侧并抬高，重新检查 5004 截图。
3. 试炼回归的进攻脚本在第二次震击后多次战败。补入闪避并验证响应为 Evade，利用实战攒满的共鸣融合，最终首次失败、第二次胜利、签约后再胜。
4. 菜单标题尝试的字体在离屏窗口中未绘制。改用引擎字体，并复核 1080p 标题图。

未覆盖真人操作手感、鼠标逐项点击、系统强制中断写档、跨设备、普通窗口长时运行及正式建模后的性能。使用测试输入执行回归，无实体键鼠人工测试。

## 0.4.0 人灵共战

最终构建批次 `20261224-154314-237`。UE 5.7.4，Win64 Development。对应代码提交 993bef1。

| 检查 | 结果 |
|---|---|
| `python Tools/verify.py --compiler both` | MSVC 与 GCC 各 26 项，零失败。仅覆盖离线规则 |
| `Tools/LingQi.ps1 Package` | UHT、UBT、Cook、Stage、Archive 完成，BuildCookRun 成功 |
| Smoke、Combat、Duel、Level、Guardian | UnrealEditor-Cmd 和独立包各 5 项通过，对应日志位于 Saved/Logs，以构建批次开头 |
| 直接启动 Windows/ProjectLingQi.exe | `20261224-160311-028-GuardianPackageQC.log`，D3D12 离屏 1920 × 1080，人灵共战通关，九种声音播放状态均已触发 |
| `python Tools/MakePlayable.py 20261224-154314-237` | 41 个文件，278679134 字节，ZIP 全量 CRC 通过 |
| 全新解压后启动 | `20261224-160450-505-GuardianPackageQC.log`，1280 × 720，共战至封印全程通过，退出码 0 |

自动化使用引擎模拟键鼠事件。Guardian 检查门洞、角落、阶梯和开放场地的空间，检查 Q 连按、手动收回、耗尽、拒绝低灵力召唤和恢复。先对移动敌人放空灵戟，再对近身敌人命中。玄戟自动攻击和指令攻击后主角完成击杀。登阶时化为灵火，山顶恢复，再与首领战斗并封印。Level 保留独立的单人反复通关测试，覆盖主动躲蛇、战败复活和重开。

图形复测带 `-RenderOffscreen -ForceRes -UseFixedTimeStep -FPS=60 -LingQiGuardian -LingQiCapture -LingQiVerifyAudio -DeterministicAudio`。引擎使用非实时音频设备，测试检查九种音效返回的播放组件。蛇嘶提示早于首发地裂 68 个模拟帧。没有据此推断真实硬件帧率或实体扬声器效果。

实机片段来自编辑器游戏模式 `20261224-152954-499-GuardianRender.log`。补入脚步、风和钟声后的回放 `20261224-154129-088-GuardianRender.log` 与原有 60 个声效事件的触发帧一致。用 Tools/MakeHighlights.py 选取 1070 个连续片段内的画面，按事件日志混入原音效。短片为 35.67 秒，1280 × 720、30 fps、H.264 与 AAC，已完整解码并试听。测试中的等待和重复操作经过剪辑。

初次统一编译有同名符号，早期共战测试在局部召唤之后未能立即接 Q，静音导入还触发过 BINKA 解码器断言。修复方法见 [问题记录](KNOWN_ISSUES.md)。当前批次未发现失败标记。其他机器、手柄、极端边角和持续性能未测。

## 0.3.1 幽灯旧巷

UE 5.7.4 批次 `20261224-001235-208` 成功完成 BuildCookRun。编辑器进程与归档程序各通过 Smoke、Combat、Duel、Level。`Saved/Logs/20261224-002025-248-PackageRender.log` 记录独立入口 D3D12 离屏、强制 1920 × 1080 验收通过。第一发蛇袭翻滚出圈后 200 血不变，随后故意战败、山顶复活、再次击杀、按 F 封印与重开。主角 17 个部件、163938 个三角面。离线规则 MSVC 与 GCC 各 26 项通过。

## 0.3.0 历史结果

## 结论

0.3.0 已通过阶段 1 至 3 的自动验收。环境详见 [环境记录](Docs/ENVIRONMENT.md)，独立规则见 [离线报告](Docs/PortableChecks.txt)。

## 0.3.0 Win64 对战与交付

执行 `powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File .\Tools\LingQi.ps1 Package`。20261223-220736-431 批次构建 Development Editor 和 Game 均成功。烹饪 441/441 项，日志 0 错误、0 警告。归档在 Packaging/20261223-220736-431/Windows，UAT 退出 0。两种游戏进程各跑一次移动、假人、对战。以 60 Hz 固定步长、退出码和日志标记校验，6 个日志均为 PASS。

| 真实 UE 场景 | 结果 |
|---|---|
| 执刃亡灵追击，无输入 | 由约 10.5 米接近至约 1.37 米。生命依次 200 → 140 → 80 → 20 → 0，判负并复活 |
| 再次挑战，四连轻击 | 敌人 132 → 108 → 78 → 42 → 0。主角 200，胜利 |
| 铁甲卫，重重再接四轻 | 第一次护甲 1、血 145，第二次破甲、血 130。主角被打掉 90，取胜时剩 110 |
| 引魂术士 | 初始距离 10.5 米，弹道实扣 40，主角接近并用连段取胜，剩 120 |
| 每场结束 | 3 秒后回到出生点，生命全满、解锁、对手清理，恢复训练模式 |
| 独立入口 | Windows/ProjectLingQi.exe 加 -RenderOffscreen -windowed -ResX=1280 -ResY=720 -LingQiCapture -UseFixedTimeStep -FPS=60，分别加 -LingQiDuel、-LingQiCombat。220940 与 221542 两份 PackageRender 日志均 PASS 且退出 0 |
| ZIP | LingQi-0.3.0-Win64.zip，275376884 字节，40 项 CRC 验证通过。解压到另一目录，未传玩法测试参数，D3D12 载入 LQGameMode 与 16 个阻挡体，截图核对可见三种挑战，自动退出 0 |

MSVC 与 GCC 各通过 26 项。新增静态可见图的穿门、绕柱、绕栏和平台入口用例。GCC 4.9 首次将数组初始化判为缺失字段，改用显式 fill 后仍保持 -Werror。初次实战图显示主角遮挡敌人，调整锁定视角并以同一敌人重新渲染确认改善。

局限包括实物键鼠与长时间运行、动态绕障、台阶追击、背击和击飞距离、远程弹体擦墙与其他电脑启动。此处均未给出实测帧率。见 [操作记录](Docs/PlayGuide.md)。

## 阶段 2 验收

执行 `Tools/LingQi.ps1 Package`。20261223-213942-362 批次用 BuildCookRun 烹饪、打包、归档均成功。UE 和打包目录下的游戏进程分别通过两项测试。独立启动 Windows/ProjectLingQi.exe，使用 -game -RenderOffscreen -windowed -ResX=1280 -ResY=720 -LingQiCombat -LingQiCapture -UseFixedTimeStep -FPS=60。20261223-214609-597-PackageRender.log 记录 LQ_COMBAT PASS、退出 0。图形核对包含锁定、资源、预警、伤害、弹反，手动体验另列。

| 自动操作 | 实测结果 |
|---|---|
| 相距 373.7 厘米挥空，走近至 136 厘米 | 远处无伤，近处前摇不扣血 |
| 长按左键一秒，再右键 | 第一次只扣 24，第二次扣 60，400 剩 316，体力剩 75 |
| 左左右，再左左左左 | 分别扣 24/30/84、24/30/36/48，剩 40 |
| 右键收尾，另一假人保持在范围外 | 实扣 40，归零，3 秒后恢复 400。另一假人全程无伤 |
| 中键、双向滚轮与再次中键 | 锁定、换人、换回、解锁通过 |
| F 引招四次 | 未防御时 200 降至 172，格挡后仍 172 且体力 82。精准弹反后共鸣 8，闪避后共鸣 13 |
| python Tools/verify.py --compiler both | MSVC 和 GCC 仍各通过 22 项，输入键唯一 |

未覆盖多目标同窗、所有方向格挡、极低帧率边界、真实键鼠与长期稳定性。

## 引擎安装后复验

- Epic 清单的 bIsIncompleteInstall 为 false。Check 返回 0，Build 首次报 C1083，添加模块私有 include 根路径后重新编译通过，产物为 Binaries/Win64/UnrealEditor-ProjectLingQi.dll。
- Smoke 用固定 60 Hz 检查生成、四面墙相机射线、行走、奔跑、跳落、翻滚、撞墙、变向、镜头实际位置与 Enhanced Input。初版模拟左移时正贴 +X 墙，故脚本失败。修正路线，朝 +Y 时先按 D 离开墙壁再 A 折返。原始位移与碰撞要求保留。
- 复测模拟 WASD、Shift、C、同帧 D 与空格、鼠标 XY。横移 100 单位的视角变化从 1.05° 调到 15°，纵向 40 单位对应 -6°。相机遮挡时 X=2386，墙内沿 X=2400，转向后恢复纵向距离 355.78 厘米。
- 无渲染日志 20261223-211749-000-UnrealEditor-Cmd-Smoke.log 和 D3D12 日志 20261223-211956-123-Render.log 均有 LQ_SMOKE PASS、退出 0。图形回归用 UnrealEditor.exe 加工程路径、-game -windowed -ResX=1280 -ResY=720 -RenderOffscreen -LingQiSmoke -UseFixedTimeStep -FPS=60。RTX 4060 确认显示了角色、披巾、门洞、红柱、灯、台阶和地面。两条 VisionOS 图标警告未阻止 Win64 运行。固定步长不能用于报告实际帧率。

## 初次安装前的基线（历史）

| 实际操作 | 结果 | 能证明的内容 |
|---|---|---|
| Get-CimInstance、nvidia-smi、Get-PSDrive、vswhere、磁盘文件名检索 | 检查完成 | Windows 11、16 GiB、RTX 4060 Laptop、工具和存储情况。搜索只覆盖可访问位置 |
| Get-AuthenticodeSignature、msiexec、VS 安装程序 | 两个签名均 Valid。Epic 返回 0。VS 先返回 1618，重试返回 0 | 安装器和目标工具链可用。Epic 启动器已打开过 |
| Get-FileHash 对照附件 | SHA-256 相同 | 28 章需求按原始字节保存 |
| git init -b main、git lfs install --local、git check-ignore、git check-attr filter | 通过 | 生成目录忽略，地图走 LFS，未关联远程库 |
| python Tools/verify.py --compiler both | 退出 0 | 15 项文件与配置检查通过，MSVC 与 GCC 分别构建并运行 22 项共享规则检查，各 0 失败 |
| Traversal-msvc.exe 250 1617 650 0.32 0.38 380 | 预期退出 1，仅跳栏项失败 | 反向用例能检出过低跳速，未改项目 ini |
| Tools/LingQi.ps1 Check、Build、Smoke | 三次均退出 1 | VS、SDK 已识别，UE 5.7 未找到。没有 UHT、UBT 或游戏进程结果 |
| cmd.exe /d /c "StartLingQi.cmd < nul" | 退出 1 | 进入 Play 流程并提示缺少引擎，窗口版游戏未启动 |
| E:\EpicGames 临时写入探针 | 写入 1 字节，关闭后无遗留 | 当前进程可写该目录，不代表 Epic 已完成安装 |

## 可重现命令

于工程根目录执行。MSVC 编译使用 vcvars64.bat 与 `cl.exe /std:c++20 /W4 /WX /EHsc /utf-8`，GCC 编译使用 `g++ -std=c++11 -Wall -Wextra -pedantic -Werror`。编译产物位于 Saved\Checks，仅为测试程序。

```powershell
python Tools/verify.py --compiler both
.\Saved\Checks\Traversal-msvc.exe 250 1617 650 0.32 0.38 380
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File .\Tools\LingQi.ps1 Check
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File .\Tools\LingQi.ps1 Build
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File .\Tools\LingQi.ps1 Smoke
```

离线检查覆盖八方向及静止、模拟量、翻滚方向、空中限制、无效时长、互斥、进度、恢复边界、30/60/120/144 个理想时间分片下的积分、地面、出生体积、四面边界、门洞、台阶和跳栏。跳跃理论顶点约 102.23 厘米。时间分片与抛物线是数学模型，不能据此报告真实帧率、碰撞或 UE 位移。

## 异常与回归

1. VS 安装被并行 MSI 任务阻塞。确认安装服务释放后重试。最终 vswhere 返回完整可用实例，MSVC 编译通过。
2. 初次 MSVC 包装命令错误转义引号，无法初始化编译器。改用固定临时命令文件后两套编译器均通过。负例后重复执行默认参数，仍全部通过。
3. 系统 Windows PowerShell 5.1 最初拒绝脚本。仅在子进程指定 RemoteSigned，复测已执行到引擎检查，未修改系统级策略。
4. 引擎检查的失败记录在 Saved\Logs\*-failed.log。首次缺失引擎时未调用 RunUAT，后续成功结果见上。

## 回归清单

- [x] 核对基础材质、形状、地图、UHT/UBT/UAT 和引擎版本，执行 Development Editor 构建并保留日志。
- [x] 运行 Smoke。要求当前日志含 LQ_SMOKE PASS，退出 0，无失败标志、断言或崩溃。看各阶段位置，核对出生、映射、相机探针、四向墙体射线、行走、加速、跳落、自由翻滚、跑动撞墙和转向。
- [ ] 开窗确认角色、面甲、披巾、石阶、矮栏、灯光和门洞可见，脚底接地。检查镜头俯仰、转圈、碰墙缩回及恢复，确认鼠标方向。
- [ ] 实体键盘逐个确认 WASD、反向同时按、斜向、Shift、C、空格、空中重复输入、无方向后撤、同帧方向与闪避、长按不连发、切出再回来不卡键。
- [ ] 重复撞击边墙和柱子，急停、斜向翻滚、跑跳越栏、逐级步行和平台落地。不得穿墙、掉出地面或永久失控。
- [ ] UE 验收通过后记录 1080p 帧时间与内存基线。打包后运行归档目录下的实际游戏，完成有画面回归。
