# Blender 5.3.1 与 UE 5.7.4 联合检查

[4K 影片](../../Heritage-4K.mp4) · [预览](../../Heritage-Preview.mp4) · [漫游](../Explore.cmd) · [Blender 源文件](../Blender/Heritage.blend) · [同机位对比](20261225-121916/compare.jpg)

对比图左侧是 E 轮，右侧是此次 UE 实拍。两侧使用相同机位和焦距。[门楼](20261225-121916/Gate.png) · [树](20261225-121916/Tree.png) · [木牌](20261225-121916/Tags.png) · [住所](20261225-121916/House.png)

## 画面与检查点

1. [树体融合](20261225-121355/sheet.jpg) 在 Blender 中将粗枝、主干和根部体素融合，平滑后加入树瘤和纵向沟槽。弯折细枝单独制作，树冠收窄后与屋檐分离。旧树被替换，保留原有游戏碰撞和挂机牌位置。
2. [建筑细节](20261225-121536/sheet.jpg) 加入筒瓦、屋脊、藤蔓、错缝石墙脚、落叶、牌绳和门楼金属纹饰。首版金属件靠字太近。
3. [材质首次运行](20261225-121848/sheet.jpg) 缩短金属件，改用 M_Patina 与 M_Veil，给山顶部分灯启用阴影。前两张画面中水幕缺失，保留作问题记录。
4. [复拍](20261225-121916/sheet.jpg) 同一构建再次运行，水幕恢复。另用 MRQ 核对第 6、8 秒，能透过水幕看见街道。第 58 秒两块姓名牌同时可读。天空和远景仍偏风格化，远楼及道路裂缝沿用上轮。高位红绳局部被新树干遮住，非主牌仍有重复。没有把外围城市列为最终通过。

## 文件范围与重跑

Blender 文件包含六个可编辑网格。前两层为树，后四层为新增的局部装饰。房屋和门楼主体、牌面文字、水幕、道路、城市、光照及镜头由 UE 工程管理。主地图路径为 /Game/RakshasaStreet/Maps/MainWorld。按 C++ 导入网格使用厘米坐标，Blender 与 UE 的轴向手性不同，导出时翻转三角形绕序。两个网格文件在 Content/Heritage 下，由 Heritage.cpp 读取。分支碰撞仍使用简化体。

从工程根目录执行下列命令。默认的检查命令不会覆盖手工编辑。要导出修改后的源文件，先保留副本，再去掉第一条末尾的 -- --check。请保留图层编号和 Pigment 顶点色。修改网格后重启 UE 即可加载。

```powershell
& E:\Blender\blender.exe -b Blender/Heritage.blend --python-exit-code 1 --python Tools/ExportHeritage.py -- --check
powershell -File Tools/LingQi.ps1 Build
powershell -File Tools/Street.ps1 Stills
powershell -File Tools/Street.ps1 ExploreCheck
powershell -File Tools/Street.ps1 UHD
powershell -File Tools/Street.ps1 Encode
```

完全重新生成将替换 Heritage.blend 和两个运行时网格，先另存手工修改。重建命令为 `& E:\Blender\blender.exe -b --factory-startup --python-exit-code 1 --python Tools/Heritage.py`。该脚本同时调用 Courtyard.py。Materials 模式会补齐缺失的材质。UE 运行时需要保留 Content/Heritage。旧独立包和旧影片均未覆盖。