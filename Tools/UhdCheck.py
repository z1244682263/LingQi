from PIL import Image
from pathlib import Path
import sys
ids=list(map(int,sys.argv[1:])) or [144,192,336,504,672,840,1032,1200,1392,1584,1848,1871]
if not sys.argv[1:]:
 for i in range(1872):
  with Image.open('Saved/UHD/MainSequence.%04d.jpeg'%i) as im:
   assert im.size==(3840,2160)
a=Image.new('RGB',(960,180*((len(ids)+2)//3)))
for j,i in enumerate(ids):
 with Image.open('Saved/UHD/MainSequence.%04d.jpeg'%i) as b:
  b.draft('RGB',(320,180))
  a.paste(b.resize((320,180)),(320*(j%3),180*(j//3)))
a.save('Saved/uhdCheck.jpg',quality=95)
