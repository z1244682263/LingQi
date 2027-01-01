from PIL import Image
import sys,shutil
from pathlib import Path
target=Path('ArtReview')/sys.argv[1]
target.mkdir(exist_ok=False)
w=int(sys.argv[2]);h=w*9//16
sheet=Image.new('RGB',(3*w,6*h))
for i,label in enumerate(('06','08','14','21','28','35','43','50','58','66','77','Gate','Tree','Tags','House','Market','Braid','Ridge')):
 f=Path('Saved/Screenshots/WindowsEditor')/('Review-view%04d.png'%i)
 shutil.copyfile(f,target/(label+'.png'))
 sheet.paste(Image.open(f).convert('RGB').resize((w,h)),(i%3*w,i//3*h))
sheet.save(target/'sheet.jpg',quality=95)
