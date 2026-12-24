"""Assemble an actual 60 Hz UE test run captured every other frame.
Usage: python Tools/MakeHighlights.py <log> <frames-dir> <output.mp4> --ffmpeg <executable>
Requires Python, numpy and ffmpeg. The only audio input is the project's original effects.
"""
import argparse
import re
import subprocess
import wave
from pathlib import Path

import numpy as np

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("log", type=Path)
parser.add_argument("frames", type=Path)
parser.add_argument("out", type=Path)
parser.add_argument("--ffmpeg", default="ffmpeg")
args=parser.parse_args()
log=args.log.read_text(encoding="utf-8",errors="replace")
if "LQ_GUARDIAN PASS" not in log:
    raise SystemExit("Use one completed -LingQiGuardian -LingQiHighlights run")
offset=int(re.search(r"LQ_REEL start=(\d+)",log).group(1))-36
events=re.findall(r"LQ_REEL cue=(\w+) frame=(\d+) volume=([\d.]+) pitch=([\d.]+)",log)
shots={int(path.stem.split("-")[1]):path for path in args.frames.glob("Reel-*.png")}
# Hard cuts between test sections. Keep normal gameplay speed and the HUD.
cuts=[(36,190),(2266,2386),(2702,3070),(3480,3792),(3860,4260),(4410,5196)]
selected=[shots[k] for start,stop in cuts for k in range(start,stop,2)]
rate=48000
wavdir=Path(__file__).resolve().parents[1]/"AudioSource"
tracks=[]
count=0
for start,stop in cuts:
    samples=np.zeros(((stop-start)*rate//60,2),dtype=float)
    for cue,frame,volume,pitch in events:
        if cue=="Wind" or not start<=int(frame)-offset<stop:
            continue
        with wave.open(str(wavdir/(cue+".wav")),"rb") as src:
            assert src.getframerate()==rate and src.getnchannels()==2 and src.getsampwidth()==2
            raw=np.frombuffer(src.readframes(src.getnframes()),"<i2").reshape(-1,2)
        # Reuse the same WAV, playback pitch and level logged by the in-game mixer.
        at=(int(frame)-offset-start)*rate//60
        pos=np.arange(0,len(raw)-1,float(pitch))
        stamp=np.arange(len(raw))
        clip=np.column_stack([np.interp(pos,stamp,x) for x in raw.T])
        n=min(len(clip),len(samples)-at)
        samples[at:at+n]+=clip[:n]*float(volume)
        count+=1
    samples[-1920:]*=np.linspace(1,0,1920)[:,None]
    tracks.append(samples)
mix=np.concatenate(tracks)
# Wind is a continuously looping game effect. Keep its phase across the cuts.
bed=next((float(volume) for name,_,volume,_ in events if name=="Wind"),0.)
if bed:
    with wave.open(str(wavdir/"Wind.wav"),"rb") as src:
        raw=np.frombuffer(src.readframes(src.getnframes()),"<i2").reshape(-1,2)
    mix+=np.tile(raw,(1+len(mix)//len(raw),1))[:len(mix)]*bed
mix[:960]*=np.linspace(0,1,960)[:,None]
mix[-9600:]*=np.linspace(1,0,9600)[:,None]
mix*=min(1.8,30000/np.abs(mix).max())
wav=args.frames/"ReelMix.wav"
with wave.open(str(wav),"wb") as out:
    out.setparams((2,2,rate,0,"NONE","not compressed"))
    out.writeframes(mix.astype("<i2").tobytes())
cmd=[args.ffmpeg,"-n","-v","error","-f","image2pipe","-framerate","30","-c:v","png","-i","pipe:0",
     "-i",str(wav),"-map","0:v:0","-map","1:a:0","-c:v","libx264","-crf","16","-threads","5",
     "-pix_fmt","yuv420p","-preset","fast","-c:a","aac","-b:a","192k","-movflags","+faststart",str(args.out)]
proc=subprocess.Popen(cmd,stdin=subprocess.PIPE)
try:
    for image in selected:
        proc.stdin.write(image.read_bytes())
finally:
    proc.stdin.close()
    result=proc.wait()
if result:
    raise SystemExit(result)
print(f"{len(selected)} frames at 30 fps, {len(mix)/rate:.2f}s, {count} sound effect events")
