"""Validate and sample the encoded result using the same local FFmpeg as EncodeUHD."""
from pathlib import Path
import subprocess as sp,os,sys
from PIL import Image,ImageStat,ImageChops
ff=os.environ.get('FFMPEG',r'E:\codex\2026-11-15\new-chat\work\video_lib\imageio_ffmpeg\binaries\ffmpeg-win-x86_64-v9.0.2.exe')
dest=Path('ArtReview')/(sys.argv[2] if len(sys.argv)>2 else '20261225-121916')
for kind,shape in [('4K','3840x2160'),('Preview','960x540')]:
 f=Path('..')/(sys.argv[1]+'-'+kind+'.mp4')
 meta=sp.run([ff,'-hide_banner','-i',f],capture_output=True).stderr.decode(errors='replace')
 assert shape in meta and '24 fps' in meta and '00:01:18.00' in meta,meta
 print(f,shape,f.stat().st_size)
raw=sp.check_output([ff,'-loglevel','error','-xerror','-i',f,'-vf','scale=160:90','-pix_fmt','rgb24','-f','rawvideo','-'])
stride=160*90*3
assert len(raw)==stride*1872
sheet=Image.new('RGB',(960,1170))
stats=[]
for i in range(1872):
 a=Image.frombytes('RGB',(160,90),raw[i*stride:(i+1)*stride])
 if i%24==0:sheet.paste(a,(160*((i//24)%6),90*(i//144)))
 g=a.convert('L')
 delta=ImageStat.Stat(ImageChops.difference(g,prev)).mean[0] if i else 0
 stats.append((i,ImageStat.Stat(g).mean[0],delta))
 prev=g
print('Darkest and largest delta',min(stats,key=lambda a:a[1]),max(stats,key=lambda a:a[2]))
sheet.save(dest/'timeline.jpg',quality=93)
(dest/'metrics.csv').write_text('frame,luma,change\n'+''.join('%d,%.3f,%.3f\n'%row for row in stats))