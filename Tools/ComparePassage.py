"""Review images only. Identical crops on both sides and no exposure adjustments."""
from PIL import Image
from pathlib import Path
import sys
base=Path('ArtReview')
new=base/sys.argv[1]
sheet=Image.new('RGB',(1280,1440))
for j,key in enumerate(('35','21','66','Tree')):
 for i,d in enumerate([base/'20261225-121916',new]):
  with Image.open(d/(key+'.png')) as f:
   sheet.paste(f.convert('RGB').resize((640,360),Image.Resampling.LANCZOS),(i*640,j*360))
sheet.save(new/'compare.jpg',quality=94)
detail=Image.new('RGB',(1280,720))
for i,key in enumerate(('Market','Ridge','Braid','50')):
 with Image.open(new/(key+'.png')) as f:
  detail.paste(f.convert('RGB').resize((640,360),Image.Resampling.LANCZOS),(640*(i%2),360*(i//2)))
detail.save(new/'details.jpg',quality=95)