from PIL import Image,ImageChops,ImageStat
from pathlib import Path
import sys
base=Path('Saved/Screenshots/WindowsEditor')
def frame(i):
 with Image.open(base/('Review-clip%04d.png'%i)) as im:
  assert im.size==(960,540)
  return im.convert('RGB').resize((192,108))
if len(sys.argv)>1:
 ids=list(map(int,sys.argv[1:]))
else:
 previous=None
 stats=[]
 for i in range(1872):
  rgb=frame(i)
  grey=rgb.convert('L')
  delta=ImageStat.Stat(ImageChops.difference(grey,previous)).mean[0] if previous else 0
  stats.append([i,ImageStat.Stat(grey).mean[0],delta])
  previous=grey
 Path('ArtReview/metrics.csv').write_text('frame,luma,change\n'+''.join('%d,%.3f,%.3f\n'%tuple(a) for a in stats))
 print('darkest',min(stats,key=lambda a:a[1]),'biggest changes',sorted(stats,key=lambda a:-a[2])[:6])
 ids=list(range(0,1872,24))
sheet=Image.new('RGB',(1152,108*((len(ids)+5)//6)))
for n,i in enumerate(ids):
 sheet.paste(frame(i),(192*(n%6),108*(n//6)))
sheet.save('ArtReview/'+('spots' if len(sys.argv)>1 else 'timeline')+'.jpg',quality=93)
