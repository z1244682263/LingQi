## 街巷与山顶 · 2027-01-01

Passage.py 读取 Sophora 树体截面，生成绳索和场景细节。ExportHeritage.py 按图层编号识别两个 Blender 文件。

[检查记录](ArtReview/Passage.md)

## Blender 联合制作 · 2026-12-25

Heritage.cpp 从 UFS 读取两组厘米坐标网格，数据含坐标、法线、线性顶点色和反绕序索引。UE 程序网格保留游戏简化碰撞。

[对照与运行记录](ArtReview/Heritage.md)

## 场景 E 轮 · 2026-12-25

MainWorld 包含场景生成器与 StreetLens。PostRegisterAllComponents 挂接瞬态几何。游戏从 Entry 加载。ScenePath.py 统一生成运行时路径与序列关键帧。 [画面记录](ArtReview/README.md)

# 技术设计与接入点

## 0.7.0 场景

ALQOldStreet 使用实例网格与程序网格构建主路线。LQGameMode 按主角位置驱动水幕开口，保留碰撞和检查点。UE Python 命令使用 -run=pythonscript -EnablePlugins=PythonScriptPlugin -script=项目绝对路径/Tools/QuarterMaterials.py 创建缺失材质。开发版 -LingQiTour -LingQiStills 采集七个机位。

## 0.6.1 · 换控、试炼与读档

- 主角持有一个 ALQGuardian Pawn。两名守护灵共用表现和行动组件，独立记录生命和羁绊，切灵共享指令冷却。ALQPlayerController::MainHero 在任一控制状态均返回主角。HandOver 保留朝向及锁定并通过 Possess 和 0.52 秒视角混合切换。AI 在角色未被玩家控制时继续用 CharacterMovement。战斗结束、收回、耗尽、融合均回收控制器。
- LQGuardianControl 负责玩家输入、主角支援、减伤、追击、合击、融合与救主。伤害由统一的 Receive 处理。灵体按承伤比例扣生命。救主恢复之前的全局时间倍率。试炼的敌方巨灵仅复用显示和动作，计时、目标和震击伤害由 LQWarlord 管理，随阎烈销毁。
- LQGameMode 与 LQTrial 处理战斗区、试炼、证明和签约。按四个对手各一位登记镇岳羁绊，重复获胜幂等。试炼保留在第一关山顶。封印、认可、签约是三步独立状态。
- LQContract 为 USaveGame。v2 兼容 v1 契约，自动记录与手动记录各保存一份 FLQBookmark。每次写入另一物理槽后重读验证，加载选择有效且修订号最高的一份。遇到更高版本或全部无效时保留原文件并指示无法保存。读档复原当前段起点和共鸣，清掉对手和暂态，契约与设置全局共享。主角和武器目前固定，未做通用物品持久化。
- 菜单用 PlayerController::InputKey 和 HUD 处理。暂停时世界停止，光标和键盘驱动菜单，退出前清理按键。游戏内调整画质预设、视角、音量及跳跃/翻滚布局。画质只应用非分辨率设置。训练模式和自动化关卡与主线记录隔离，Trial 及 Menu 测试用独立 GUID 槽。

## 玄戟 · 0.4.0

主角持有独立 ALQGuardian。待命时按 Q 检查灵力和足下、四周、头顶的静态空间。6.5 米的表现体不阻挡玩家胶囊，行进路径用盒体扫掠，狭窄地段转为灵火并定期重新检查落点。凝聚时镜头平滑拉远。主角锁定优先，解锁时尝试跟踪当前对手。攻击蓄力结束时复查目标、遮挡与距离，再调用统一的 Receive。E 在场时发出指令，待命时固定目标当前位置，只生成一次战戟攻击。伤害、消耗和冷却见 Config/DefaultGame.ini，按键见 Config/DefaultInput.ini。

声音由 ULQSoundBank 初始化和分发。源文件位于 AudioSource。Tools/ImportCues.py 使用 UE 的 PythonScriptPlugin 导入，命令行启用 -AllowCommandletAudio -DeterministicAudio。Content/LingQi/Audio 由烹饪列表显式收录，运行包无需 Python。-NoSound 的逻辑回归不加载声音，带 -LingQiVerifyAudio 的 Guardian 测试会核对九个播放组件。

## 第一关 · 0.3.1

ALQGameMode 在 Entry 默认创建 ALQOldStreet，训练开关与三组历史回归保留试剑庭。路段切换按触发线、敌人生命和结算延迟推进，战败重设当前位置、目标和资源。ALQRevenant 的蛇灵固定预警时的位置，随后按水平距离结算一次，通过统一受击接口处理防御和无敌帧。角色在生成时建立分段程序网格，逐帧更新各部件变换。材质是 Content/LingQi/Materials 内的 UE 资产，脚本只在制作时使用。

## 首轮边界

目标为 UE 5.7 Launcher 版、Win64 单机、C++ 游戏模块与可扩展 Blueprint。当前提交提供原生实现与蓝图接口。没有通过编辑器生成的蓝图文件、独立地图资产、控制绑定资产或动画蓝图。暂不引入 GAS、网络复制、世界分区或未用插件。

| 入口 | 实现与责任 |
|---|---|
| ProjectLingQi.uproject 和 Source 下两个 Target | 注册运行时模块与 Enhanced Input，区分编辑器和游戏构建 |
| Core/LQGameMode | InitGame 中仅对 Entry 生成场地和 PlayerStart，优先使用该出生点。配置默认主角与玩家控制器 |
| Core/LQPlayerController | 本地玩家创建 Enhanced Input 映射，收集方向和动作，按帧转给当前拥有的角色，结束时移除本上下文 |
| Characters/LQHero | CharacterMovement、胶囊、弹簧臂、相机与动作仲裁。暴露 IsDodging 给蓝图 |
| Characters/TraversalModel.h | 无 UE 依赖的方向归一、翻滚区间、恢复时间和跳跃条件 |
| Characters/LQTrainingAvatar | 在独立场景组件中构建关节和材质，使用速度、空中状态与翻滚进度更新姿态，无碰撞 |
| World/CourtyardLayout.h、World/LQCourtyard | 16 个阻挡体共用尺寸表，颜色与碰撞分批实例化。灯光、雾和装饰在运行时构建 |
| Tests/TraversalSmoke | Development 下显式使用 -LingQiSmoke 接管动作请求。检查控制器、映射、相机、真实场景与移动 |
| 工程根目录 Tests/TraversalChecks.cpp | 与 UE 共享两个数值头文件。命令行参数由 verify.py 读取 ini 提供 |

## 生命周期、输入与物理

全局模式和默认地图在 DefaultEngine.ini。引擎资源用构造期 FObjectFinder 引用以便烹饪收集。进入游戏构建场地，出生为 (-1650, 0, 100) 厘米，胶囊半径 36、半高 90。外墙内沿 X 为 ±2400、Y 为 ±1700。主路保留完整跳跃净空。日后切换正式地图时调整默认地图、烹饪表及自动测试入口，保留编辑器中的真实 PlayerStart。不要覆盖 Entry。

移动使用累加二维动作。纵轴交换 X/Y，负方向先反号。鼠标独立传给控制器。PostProcessInput 统一仲裁同帧事件，空格与 C 同帧且可闪避时优先翻滚。跳跃和翻滚只取按下边沿。奔跑与移动每帧重采样，丢焦清空按键，控制权丢失时清理跑跳状态。重新映射目前通过 ini，更换手柄或进入菜单时应使用独立 Mapping Context 并验证按键释放。

世界时间决定动作有效区间，翻滚期间禁止二次翻滚和跳跃。翻滚结束恢复移动与跳跃，冷却结束可再次翻滚。RootMotionSource 使用固定方向和时长，CharacterMovement 负责扫掠、落地、台阶和墙面滑动。计算出的 380 厘米为无阻挡设计值。实际位移取决于 UE 物理。试验场没有瞬移补救或掉落重置逻辑掩盖测例错误。

越肩弹簧臂长 365 厘米，目标抬高 58，向右偏 46，碰撞探针 14。镜头俯仰限于 -65 至 48 度，奔跑动态视野可用配置关闭。角色每帧更新姿态和视野，场地不 Tick。仅主方向光投动态阴影，补光与四个局部灯禁用阴影。暂关运动模糊、自动曝光、动态全局光照与虚拟阴影以便先排查灰盒。未测得 FPS，1080p 60 帧仅作后续目标。

## 试剑庭战斗实现

ULQCombatComponent 由角色 Tick 更新攻击与体力，假人只使用它接收伤害和管理生命。DefaultGame.ini 中的 Moves 表以 Id 和后续轻重键连接招式。Started 输入只缓存一次，出招时结算体力。挥击轨迹和持刀姿态共用 Sample，按有效窗与当前帧交集细分，沿刀根到刀尖球扫。按本次挥击的弱引用集合去重，视线遮挡排除隔墙击中。Receive 依次判断闪避、来源方向、弹反窗口、格挡体力与生命下限。普通翻滚与攻击后摇取消共享 CanEvade。假人受击摆动，F 触发带范围、角度和遮挡判定的延迟攻击。ALQTrainingHUD 读取真实状态。灵力仅保留上限显示。

## 单挑和敌人

ALQGameMode 管理 Training / Active / Victory / Defeat，挑战开始时安全重置主角并暂时停用假人，按选择延迟生成 ALQRevenant。胜负保持 3 秒，随后恢复出生点。无对战时关闭模式 Tick。控制器中 T、Y、U 仅用于本场地。锁定将弹簧臂平滑拉远并偏转到战斗轴一侧，控制朝向仍是目标方向。

AI/LQRevenant 复用 ULQCombatComponent 和 ULQTrainingAvatar。首次感知检查距离、前方与遮挡，锁定追踪后按静态场地的矩形投影构建可见图。CourtRoute.h 用最短路径计算下一拐点，台阶保留低侧入口。角色碰撞由 CharacterMovement 负责。该方案针对单一对手和固定地形。正式地图需要独立验证导航与追踪。

执刃亡灵近身蓄势，重击可使无甲敌人离地。引魂术士出手前固定瞄准方向，LQSpiritBolt 逐帧球扫到首次命中，遇墙、施法者失效或超时销毁。铁甲卫正面减伤，强打按层削甲，破甲暂时失去保护。三种配置都放在 DefaultGame.ini。F 引招练习和单挑共享 Receive。

## 后续系统约束

- **伤害**　输入请求经状态、资源和窗口校验后生成挥击序号。对每个有效段按武器采样点扫掠，按序号和目标去重。统一入口校验无敌、格挡和弹反，结算生命、韧性与击退，最后发出 UI、音效和协同事件。AI 和玩家调用同一路径。
- **守护灵**　用稳定 ID 关联外观、技能、基础属性、契约和羁绊。召唤前检查安全体积及资源。控制器切换时保持两具 Pawn 和属性实例，保存旧上下文并移交 AI，过渡镜头后恢复输入。失败时回滚原控制权。主角专用 Drive 要在阶段 4 抽出共享控制接口。
- **状态与存档**　配置与运行态分离，利用数据资产逐步替代临时参数。永久进度存角色、契约、事件标识与版本。临时效果、召唤物对象引用和输入缓存不落盘。测试空槽、版本迁移、损坏与重复领奖。
- **验收**　离线模型只验证几何与时间规则。Smoke 要求独立日志、成功标志和正常退出。先直接调用 Drive，再用 InputKey 投送按键与鼠标事件，经过 Enhanced Input 和普通控制器逻辑。事件模拟无法替代实体输入测试。图形窗口回归和最终打包启动仍须单独记录。
