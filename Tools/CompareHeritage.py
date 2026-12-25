"""Same UE camera, no colour grading. Old build at left, Blender revision at right."""
from PIL import Image
from pathlib import Path
a=Path('ArtReview')
b=a/'20261225-121916'
sheet=Image.new('RGB',(1280,1440))
for i,key in enumerate(('Tree','House','Tags','06')):
 for j,folder in enumerate((a/'E',b)):
  with Image.open(folder/(key+'.png')) as im:
   sheet.paste(im.convert('RGB').resize((640,360),Image.Resampling.LANCZOS),(640*j,360*i))
sheet.save(b/'compare.jpg',quality=95)