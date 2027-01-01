# 街巷与山顶 · Blender 第二轮

[4K 正片](../../Passage-4K.mp4) · [预览](../../Passage-Preview.mp4) · [新增细节](20270101-153236/details.jpg) · [上轮与本轮对照](20270101-153236/compare.jpg) · [全部检查位](20270101-153236/sheet.jpg)

[漫游入口](../Explore.cmd) 使用本机 UE 5.7.4。WASD 移动，鼠标环视，F 飞行，C 播放，Esc 返回。原有游戏入口和旧版本不变。

## 画面检查

- [第一轮](20270101-152711/sheet.jpg) 从 Sophora.meshbin 的树干截面取凸包，制作七道高位红绳。门楼和远景机位能辨认树身处的红带。发现俯拍天空底部竖纹和街边偏暗。
- [第二轮](20270101-153014/sheet.jpg) 修改云层投影和雾色过渡。第一次运行新天空时，开场出现黑色天空与引擎提示。保留这组问题截图。
- [第三轮](20270101-153236/sheet.jpg) 为绳结补黄铜束口和流苏，增加塔楼栏杆、檐下支撑和灯具支架。复拍后开场正常，另查 MRQ 原始帧。第 35 秒云下过渡改善，第 58 秒木牌仍清楚。街边物件以漫游近看为主，正片沿用原有中轴机位。

[门楼](20270101-153236/Gate.png) · [树](20270101-153236/Tree.png) · [木牌](20270101-153236/Tags.png) · [住所](20270101-153236/House.png) · [街边](20270101-153236/Market.png) · [树绳](20270101-153236/Braid.png) · [塔楼](20270101-153236/Ridge.png)

## 重跑

[Passage.blend](../Blender/Passage.blend) 仅保存新增四层，使用厘米和世界坐标，上一轮树与附属构件在 [Heritage.blend](../Blender/Heritage.blend)。UE 的 Heritage.cpp 读入运行时网格，LQGrove.cpp 管理挂接和远楼。建筑主体仍由 UE 生成。临街装饰没有新增阻挡碰撞。非主楼的窗户和屋顶仍有重复，新增塔楼以远景构图为主，不能进入。没有更新独立包。

在工程目录内运行。保留手改文件后再重建。下列第一行仅做回读检查，移除最后的 -- --check 才会导出修改。全量重新生成模型使用 `& E:\Blender\blender.exe -b --factory-startup --python-exit-code 1 --python Tools/Passage.py`，会写入 Passage.blend 和 Passage.meshbin。

```powershell
& E:\Blender\blender.exe -b Blender/Passage.blend --python-exit-code 1 --python Tools/ExportHeritage.py -- --check
powershell -File Tools/LingQi.ps1 Build
powershell -File Tools/Street.ps1 Stills
powershell -File Tools/Street.ps1 ExploreCheck
powershell -File Tools/Street.ps1 UHD
powershell -File Tools/Street.ps1 Encode
```

Tools/ComparePassage.py 使用检查目录名生成同机位对照。Tools/CheckHeritage.py 使用视频前缀和检查目录名验证视频并生成每秒抽帧。