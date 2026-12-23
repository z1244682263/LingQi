# 环境核对 · 2026-12-23

数据来自执行工程命令的 Windows 桌面会话，未使用远程构建机的配置。初查命令包括 Get-CimInstance、Get-PSDrive、Get-Command、nvidia-smi、vswhere、注册表与 Epic 清单查询。按文件名在 C、D、E 可访问路径中另查 UnrealEditor.exe、UnrealBuildTool.dll、RunUAT.bat、EpicGamesLauncher.exe、cl.exe、rc.exe 和 blender.exe。无权读取的路径内容未知。

| 项目 | 实测情况 |
|---|---|
| 系统 | Lenovo 82YA，Windows 11 家庭版中文版 x64，10.0.26200 |
| CPU | Intel Core i7-13700H，14 核 20 线程 |
| 内存 | 两条各 8 GiB，合计 16 GiB，系统可见约 15.8 GiB |
| 显卡 | GeForce RTX 4060 Laptop GPU，驱动 572.16。nvidia-smi 报告 8188 MiB。WMI 的 32 位 AdapterRAM 值不用于显存判断 |
| 初查磁盘 | C 约 43.1 GiB，D 约 91.6 GiB，E 约 240.5 GiB 剩余 |
| 部署后抽样 | C 约 37.3 GiB，E 约 232.6 GiB 剩余。系统其他程序也会影响数值 |
| 工作目录 | `E:\codex\2026-12-23\new-chat-2`。原有空的 work、outputs，无工程和仓库 |
| 唯一工程目录 | `E:\codex\2026-12-23\new-chat-2\outputs\ProjectLingQi`。外部 `E:\GameDev\ProjectLingQi` 初查为空，未写入该目录 |
| Epic 启动器 | 初始未检出，经用户同意安装，签名有效，MSI 退出 0。更新后程序版本 20.3.13-0+UE5，路径 `E:\EpicGames\Launcher\Portal\Binaries\Win64\EpicGamesLauncher.exe` |
| UE5 | 已通过 Epic 安装 5.7.4，CL 51494982，`E:\EpicGames\UE_5.7`，清单完整。安装大小 28,204,763,154 字节，含模板及引擎源码 |
| 构建与资产 | 随附 .NET 8.0.412、UHT 与 UBT 已用于实际编译。核对了 RunUAT、第三人称模板、Entry、Cube、Sphere 和 BasicShapeMaterial，已运行 D3D12 游戏 |
| Visual Studio | 初始未检出。经同意安装 Community 2022 17.14.47，17.14.38010.16，`E:\VS2022\Community`。共享与包缓存目录为同级 Shared、Cache |
| 工作负载 | vswhere 同时查得 NativeGame、NativeDesktop、VC.Tools.x86.x64、Windows11SDK.26100。安装记录含 UE IDE 支持和调试工具。安装器最终返回 0，isComplete 和 isLaunchable 为真，isRebootRequired 为假 |
| MSVC | v143，cl.exe 产品版本 14.44.35230.0。工具目录 `E:\VS2022\Community\VC\Tools\MSVC\14.44.35207`，成功编译并运行 x64 检查 |
| Windows SDK | `C:\Program Files (x86)\Windows Kits\10`，头文件和库 10.0.26100.0，资源编译器版本 10.0.26100.9457。共享组件由官方安装程序放置 |
| .NET | 全局可见运行时 6.0.27、7.0.20、8.0.34。dotnet --list-sdks 无全局 SDK 条目。优先验证 UE 随附的 .NET 工具 |
| Git | 2.56.0.windows.4，LFS 3.8.1，在当前 Codex 会话可用。仅本地初始化，未关联远端 |
| Python / 其他 | E:\AI_env\python.exe 3.11.9，Strawberry i686 GCC 4.9.2，PowerShell、Node、rg、winget 可用。Blender 未检出。GCC 仅用于独立规则测试 |

## 安装依据与限制

[官方引擎流程](https://dev.epicgames.com/documentation/en-us/unreal-engine/install-unreal-engine) 要求使用 Epic 账号登录并处理许可。用户已批准安装，实际登录与协议选择由本人完成。安装时短暂隐藏游戏库并重启启动器，安装后已还原游戏库及最小化到托盘选项。默认安装位置改为 E:\EpicGames。未领取商品。VS 版本选取依据为 [Epic 5.7 兼容表](https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine?application_version=5.7)，组件和路径参数见 Microsoft 的 [工作负载清单](https://learn.microsoft.com/en-us/visualstudio/install/workload-component-id-vs-community?view=vs-2022) 与 [安装参数](https://learn.microsoft.com/en-us/visualstudio/install/use-command-line-parameters-to-install-visual-studio?view=vs-2022)。

开发首轮先用双并行编译、720p 开窗、无渲染物理检查，再做 1080p 负载测试。开发包 0.3.0 已完成 UAT 烹饪、归档和独立程序 D3D12 离屏渲染。当前没有实际 GPU 帧时、帧率、着色器编译耗时或烹饪性能结论。
