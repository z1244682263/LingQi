# 《灵契》工程约定

## 接手和交付

- 使用简体中文。第一步依次阅读本文件、PROGRESS.md、TECHNICAL_DESIGN.md、KNOWN_ISSUES.md、DEVELOPMENT_PLAN.md。检查 git status 和已有改动，再按 PROJECT_BRIEF.md 的 28 章需求工作。完整需求文件为用户原文，保持字节不变。
- 收到“继续开发”“继续”“接着做”“下一步”即执行 PROGRESS.md 的下一项。按阶段 0 至 8 验收，无需为普通实现决策等候指示。引擎缺失时先做可单独验证的部分，保留真机验收门槛。
- 每轮实际改文件、执行可用构建和回归、检查首个有效错误、记录修复和未测项。更新 PROGRESS.md、TEST_REPORT.md、CHANGELOG.md 和已知问题。依原文第 27 章分十项汇报，标明实现、编译、运行与验证各自状态，禁止估算完成百分比。

## 技术约束

- 单机 Windows PC 第三人称 3D ARPG。保留人灵共战。UE5 C++ 与 Blueprint，Enhanced Input。工程名 ProjectLingQi，显示名可变。使用 UTF-8，遵循 UE 类型前缀和反射规范，显式 include，按职责拆分。
- Source/ProjectLingQi 放运行时模块与 UE 测试。Config 放可调参数。正式资产归 Content/LingQi，避免中文资源路径。Tools 和 Tests 用于自动化，Docs 存辅助记录。根目录保存进度与长期设计。
- 逻辑与外观、角色与控制权分离，核心数值配置化。禁止在通用战斗中写死姓名、武器、技能或契约上限。检查 Tick 必要性。使用版本对应的本地头文件或 Epic 文档核对 API。
- 依 README.md 用 Tools/LingQi.ps1 检查、编译、运行、测试及打包。离线用 python Tools/verify.py。离线验证不得冒充 UHT、UBT、游戏实机或性能验证。禁止伪造二进制资产或用其他引擎替代 UE5。
- 保护用户工作，不做破坏性清理、远端上传、未经许可的系统改动或引擎源代码修改。大型安装、付费和不可逆操作须先获许可。本轮已获准为项目安装 Epic、UE 5.7、VS 2022 C++ 及配套 SDK，优先 E 盘。账号、许可确认由用户处理。
- 仅用原创、自有或许可允许的资产。所有下载和安装的技能存 E:\skills，skill-installer 总是带 --dest E:\skills。保留目录映射，不在 C 盘复制。若需要 Agent Reach 或 Humanizer，直接读对应 E:\skills 子目录。
