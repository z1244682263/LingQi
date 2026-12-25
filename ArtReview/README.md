# 第一关环境检查 · RakshasaStreet

[4K 电影](../../Street-E-4K.mp4) · [轻量预览](../../Street-E-Preview.mp4) · [每秒抽帧](E/timeline.jpg) · [最新检查表](E/sheet.jpg) · [MRQ 抽帧](E/UHD.jpg)

## 操作

双击工程根目录的 Explore.cmd。WASD 移动，鼠标环视，左 Shift 加速，空格跳跃。F 开关飞行，飞行时空格升高，左 Ctrl 降低。C 开始电影，Esc 返回漫游，再按 Esc 退出。使用原游戏的按键配置时方向键可能随存档变化。PlayLingQi.cmd 保留原战斗模式。旧独立包没有更新。

打开 ProjectLingQi.uproject，在内容浏览器进入 RakshasaStreet/Maps/MainWorld。地图保存场景生成器和电影机。生成器加载时按 C++ 参数建立实例和网格，几何修改应改 World 源码并编译。Sequences/MainSequence 有一段摄影机轨道和焦距关键帧。编辑器用于场景与电影制作，漫游走专用入口。两种入口都使用 LQOldStreet。关卡沿用原有约 190 米路线和 16 米高差，未按最初的 800 米街长和 80 米高差扩建。

## 画面记录

|检查点|看到的问题和处理|
|---|---|
|[A](A/sheet.jpg)|字序正确。第 58 秒树根盖住文字。天空接近粉白，湿地连成一片。|
|[B](B/sheet.jpg)|减小积水反光，换紫云，增加瓦面、门廊、木格和碎石。右牌还被遮挡，屋顶与树枝相交。|
|[C](C/sheet.jpg)|调整根系夹角、低枝高度和机位，两块牌可读。加强檐下构件与窗灯。|
|[D](D/sheet.jpg)|调整山顶横向视野。完成 [4K 木牌试帧](Tags-4K.png) 和第一版 MRQ 全片。|
|[E](E/sheet.jpg)|补托架、柱箍和铆钉，加 Niagara 后重渲。门侧粒子略亮，树冠分叉、远楼窗格和坡面仍显规则。|

[门楼](E/Gate.png) · [灵槐树](E/Tree.png) · [木牌](E/Tags.png) · [住所](E/House.png)

[6 秒](E/06.png) · [8 秒](E/08.png) · [14 秒](E/14.png) · [21 秒](E/21.png) · [28 秒](E/28.png) · [35 秒](E/35.png) · [43 秒](E/43.png) · [50 秒](E/50.png) · [58 秒](E/58.png) · [66 秒](E/66.png) · [77 秒](E/77.png)

对照原视频，门楼和冷暖关系接近，水幕仍偏实，旧街广告箱和窗光偏均匀。35 秒城市轮廓的雾中层次、43 秒居民楼细节和山顶岩坡仍不足。树下木牌可辨，但其余小牌变化少。住所外墙干净，缺乏积灰和雨蚀。按用户要求，以上仍为待审版本。

## 重跑

在工程目录运行 PowerShell。UE 5.7.4 在 E 盘。关闭占用工程的编辑器再编译。普通重拍只需 Stills。Director 会重建主序列中的绑定与机位，请先保存人工编辑的副本。

```powershell
python Tools/ScenePath.py
powershell -File Tools/LingQi.ps1 Build
powershell -File Tools/Street.ps1 Materials
powershell -File Tools/Street.ps1 Director
powershell -File Tools/Street.ps1 Stills
powershell -File Tools/Street.ps1 ExploreCheck
powershell -File Tools/Street.ps1 Proof
powershell -File Tools/Street.ps1 UHD
powershell -File Tools/Street.ps1 Encode
```

Materials 调用 ArtSurfaces、Dusk 和 Motes，复用已有资产。字体轮廓已提交，重刻才需运行 Tools/Carve.py，使用本机楷体、numpy、fontTools 和 mapbox-earcut。检查图工具使用 Pillow。Encode 可用 FFMPEG 环境变量指定程序。UHD 使用 DailyUHD，一次时间采样，3840×2160，24 fps，JPEG 序列。Master 使用 UHD24，四次时间采样，PNG 序列。Proof 只输出第 1392 帧。完整影片由 UHD 生成，未使用音轨。Preview 可另拍运行时序列。旧帧目录按时间另存。

结界主体使用 M_TideGate 动态遮罩。NS_Motes 从本机 UE 的 FountainLightweight 模板派生。环境使用高度雾与程序云，未启用 Lumen、Nanite、体积雾或电影景深。按要求未安装 Blender，无 blend 文件。
