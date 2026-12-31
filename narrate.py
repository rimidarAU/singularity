# reads lines.txt aloud into voice/, one clip a line. Needs the voice model: see README.md
import json,subprocess
from speak import *
L=[l.rstrip('\n').split('|')[1] for l in open('lines.txt')];D=[]
for k,x in enumerate(L):
  a,p=say(x,'bm_george',1.0 if k in(5,6,7,8) else .97);a*=.11/np.sqrt((a[np.abs(a)>.01]**2).mean());subprocess.run(['ffmpeg','-v','error','-y','-f','f32le','-ar','48000','-ac','1','-i','-','-sample_fmt','s32','-bits_per_raw_sample','24',f'voice/{k}.flac'],input=a.astype('<f4').tobytes(),check=True);D.append(len(a)/48000);print(k,round(D[-1],2),p[:88])
json.dump(D,open('dur.json','w'))
