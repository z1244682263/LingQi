# 已知问题与处理记录

## P0 · 尚未检测到 UE 5.7

- 复现方式为 `.\Tools\LingQi.ps1 Check`、`Build`、`Smoke` 或双击 `StartLingQi.cmd`，本次均在引擎探测处停止，退出 1。日志为 `Saved\Logs\*-failed.log`。
- 已排除 VS 和 SDK 缺失。Launcher 已安装，未检出引擎清单及对应引擎目录。Epic 登录、许可、引擎下载和验证尚需完成。引擎若位于自定义目录，可执行 `.\Tools\LingQi.ps1 Check -EngineRoot '实际目录'`。目录应直接包含 Engine。
- 先检查引擎与基础资产，再构建、自动测试、开窗测试。未调用 UBT 之前不要将该问题记为 C++ 语法错误。后续首个编译错误查 `Saved\Logs\*-EditorBuild.log` 和 `%LOCALAPPDATA%\UnrealBuildTool\Log.txt`。

## P1 · 真实运行待验收

- 仅内置 Entry 地图在进入游戏时生成灰盒。编辑器视口停在空地图时需要按 Play。尚未验证 UE 5.7 的默认地图、材质 Color 参数、鼠标 Y 方向、翻滚根运动、前后台切换、相机碰撞、模型接地和动态光照。
- 使用 [实机清单](TEST_REPORT.md) 执行回归。失败时保留 `Saved\Logs` 与 `Saved\Crashes`。禁止用移除测试、绕过碰撞或伪造资产修复。
- 当前没有独立游戏包、正式蓝图资产、骨骼资源、音频或后续战斗系统，暂不进行性能承诺。

## P2 · Epic 权限日志观察

启动器曾记录 `FixLauncherInstallDirectoryPermissions` 返回 5，发生于修改目录访问控制时。在 E:\EpicGames 以当前用户新建临时文件并写入 1 字节成功，关闭后确认无遗留。没有调整系统权限。暂无证据表明该条日志会阻塞引擎下载。若启动器实际报错，按错误码重新诊断，先查 `%LOCALAPPDATA%\EpicGamesLauncher\Saved\Logs` 中对应时间的安装事件，注意日志隐私。

## 已解决

- VS 首次安装报 1618，日志指向另一个 Windows Installer 任务。等 Epic 更新结束后重试，安装最终返回 0。
- Python 将带引号的 cmd 命令再次转义，vcvars64.bat 路径被误解析。改为在 Saved\Checks 写入固定的临时编译命令文件，MSVC 回归通过。
- Windows PowerShell 5.1 默认禁止加载脚本。启动入口仅在当前进程使用 RemoteSigned，已验证能进入环境检查，未更改全局设置。
