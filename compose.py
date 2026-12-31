# lays the few words over the picture. compose.py W first count out.mp4   |   compose.py W at t t t ... (stills to stdout png tile)
import numpy as np,subprocess,sys
from PIL import Image,ImageDraw,ImageFont,ImageFilter
W=int(sys.argv[1]);H=W*9//16;k=W/1920;FPS=24
C=[tuple(map(float,l.split())) for l in open('cues.txt')];E=[c[1] for c in C];C=[c[0] for c in C];L=float(open('end.txt').read());tc=E[13]+.45;into=C[3]+3.5
at=lambda n,f:C[n]+(E[n]-C[n])*f
# start, end, big line(s), small line, drift in px per second, y of the last big baseline
T=[(1.5,5.9,['How a Black Hole','Is Formed'],'',0,900,190),
 (at(1,.05),at(1,.52),['25 Suns'],'',0,900,170),
 (at(1,.55),E[2]+.3,['Gravity'],'',16,760,170),(C[2]+.1,E[2]+.3,['Heat'],'',-10,925,170),
 (into+.4,C[4]-.1,['Hydrogen'],'6.7 million years',0,880,190),(C[4]+1.8,C[5]-.15,['Helium'],'840,000 years',0,880,190),
 (C[5]+.05,C[6]-.1,['Carbon'],'520 years',0,880,190),(C[6]+.05,C[7]-.1,['Neon'],'11 months',0,880,190),(C[7]+.05,C[8]-.1,['Oxygen'],'5 months',0,880,190),(C[8]+.05,E[9]+.3,['Silicon'],'18 hours',0,880,190),
 (C[10]+.3,E[10]+.2,['Iron'],'Gives nothing back',0,880,190),
 (C[12]+.4,tc,['4,000 km'],'Roughly the width of the core',0,880,190),(tc+.7,C[14]+.9,['60 km'],'The width of the core, to scale',0,880,190),
 (at(15,.62),E[15]+1.1,['Supernova'],'',0,900,190),
 (at(17,.42),E[17]+.1,['Under 2 Suns'],'A neutron star',0,880,170),(C[18]+.1,E[18]+.3,['Over 3 Suns'],'Nothing we know of can stop it',0,880,170),
 (at(20,.15),E[20]+.6,['Event horizon'],'',0,900,170),
 (at(22,.02),E[22]+.3,['10 Suns'],'60 km wide',0,880,170),(C[24]+.2,E[24]+.4,['The Sun'],'Too light',0,880,170),
 (L-4.6,L-.5,[],'singularity.egodeathsquad.au|Pictures and voice made by computer. Not to scale, except where the film says so.',0,880,0)]
big=lambda s:ImageFont.truetype('font/big.ttf',max(1,int(s*k)));small=lambda s:ImageFont.truetype('font/small.ttf',int(s*k))
def card(c):
  a,b,lines,sub,dr,y,size=c;m=Image.new('L',(W,H),0);d=ImageDraw.Draw(m);x=110*k
  for i,l in enumerate(reversed(lines)):d.text((x-6*k,(y-i*size*.88)*k),l,font=big(size),fill=255,anchor='ls')
  if sub:
    for i,l in enumerate(sub.split('|')):d.text((x,(y+(84 if lines else 0)+i*54)*k),l,font=small(58 if lines else 50 if i==0 else 34),fill=255,anchor='ls')
  s=np.asarray(m.filter(ImageFilter.GaussianBlur(34*k)),'f4')/255;s2=np.asarray(m.filter(ImageFilter.GaussianBlur(7*k)),'f4')/255
  bb=m.getbbox();p=int(110*k);r=(max(0,bb[0]-p),max(0,bb[1]-p),min(W,bb[2]+p+int(200*k)),min(H,bb[3]+p));q=np.s_[r[1]:r[3],r[0]:r[2]]
  return a,b,dr,r,(np.asarray(m,'f4')/255)[q],np.clip(1-(1-np.clip(s*1.05,0,.62))*(1-.35*s2),0,1)[q]
K=[card(c) for c in T];ink=np.array([255,247,232],'f4')
def shift(m,d):  # sub-pixel slide
  i=int(np.floor(d));f=d-i;o=np.roll(m,i,1);return o*(1-f)+np.roll(o,1,1)*f
def lay(f,t):
  for a,b,dr,r,m,s in K:
    if a<=t<=b:
      o=min(1,(t-a)/.35,(b-t)/.35);o=o*o*(3-2*o);d=dr*(t-a)*k
      if dr:m=shift(m,d);s=shift(s,d)
      q=f[r[1]:r[3],r[0]:r[2]];v=q*(1-(s*o*.8)[...,None]);v+=(ink-v)*(m*o)[...,None];q[...]=v+.5
  return f
def film(a):return subprocess.Popen(['./film',str(W),str(H),str(FPS),'cues.txt']+a,stdout=subprocess.PIPE,bufsize=W*H*3)
read=lambda p:np.frombuffer(p.stdout.read(W*H*3),'u1').reshape(H,W,3).copy()
if sys.argv[2]=='at':
  ts=[float(eval(x)) for x in sys.argv[4:]];n=int(sys.argv[3]);p=film(['at']+[str(t) for t in ts]);S=Image.new('RGB',(n*W,-(-len(ts)//n)*H))
  for i,t in enumerate(ts):S.paste(Image.fromarray(lay(read(p),t)),(i%n*W,i//n*H))
  S.save('look.png')
else:
  a,n=int(sys.argv[2]),int(sys.argv[3]);p=film([str(a),str(n)])
  e=subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s',f'{W}x{H}','-r',str(FPS),'-i','-','-vf','scale=out_color_matrix=bt709:out_range=tv','-c:v','libx264','-preset',sys.argv[5],'-crf','14','-pix_fmt','yuv420p','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709',sys.argv[4]],stdin=subprocess.PIPE)
  for i in range(n):e.stdin.write(lay(read(p),(a+i)/FPS).tobytes())
  e.stdin.close();e.wait()
