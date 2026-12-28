import re,glob,pathlib,sys
src=open(glob.glob('/root/.claude/skills/synced/*/thinkers-cartoon/scripts/build.py')[0]).read()
i=src.index('WORDS={');j=src.index('# English names')
S={};exec(src[i:j])
from kokoro_onnx import Kokoro
_k=Kokoro('/root/kokoro/kokoro-v1.0.onnx','/root/kokoro/voices-v1.0.bin')
L=[]
for l in open('/home/claude/rb/script.txt'):
    l=l.strip()
    if not l:continue
    if l[0]=='#':sec=l[2:];continue
    t,p=l.split('|');L.append((sec,t,float(p)))
