# 验收报告 · 2026-12-23

## 结论

阶段 1 的编译和引擎内验收通过。环境详见 [环境记录](Docs/ENVIRONMENT.md)，独立规则见 [离线报告](Docs/PortableChecks.txt)。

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
