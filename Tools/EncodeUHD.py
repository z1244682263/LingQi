"""Accept a live MRQ frame folder or encode a complete run. Never replace a movie."""
from pathlib import Path
from subprocess import Popen
from time import monotonic,sleep
import os,sys
ff=os.environ.get('FFMPEG',r'E:\codex\2026-11-15\new-chat\work\video_lib\imageio_ffmpeg\binaries\ffmpeg-win-x86_64-v9.0.2.exe')
base=Path('..')/sys.argv[1]
args=[ff,'-hide_banner','-loglevel','error','-n','-framerate','24','-f','image2pipe','-vcodec','mjpeg','-i','-']
for suffix,width,crf in [('-4K',3840,'17'),('-Preview',960,'16')]:
 output=base.with_name(base.name+suffix+'.mp4')
 if output.exists():raise FileExistsError(output)
 args+=['-map','0:v','-an','-c:v','libx264','-pix_fmt','yuv420p','-threads','7' if width==3840 else '2','-preset','veryfast','-crf',crf,'-vf',f'scale={width}:-2:in_range=full:out_range=tv:out_color_matrix=bt709','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-movflags','+faststart',str(output)]
with Popen(args,stdin=-1) as job:
 for i in range(1872):
  f=Path('Saved/UHD/MainSequence.%04d.jpeg'%i)
  start=monotonic()
  while True:
   if monotonic()-start>240:raise TimeoutError(f)
   try:
    data=f.read_bytes()
    if data.endswith(b'\xff\xd9'):break
   except OSError:pass
   sleep(.2)
  job.stdin.write(data)
 job.stdin.close()
 if job.wait():raise RuntimeError('Check encoder log')
print('ENCODE 1872 PASS')
