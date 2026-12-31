# The score, made from nothing but sums. Hums rise with each fuel, stop when the fire stops, and one low hit marks the collapse.
import numpy as np,wave,sys
SR=24000;C=[tuple(map(float,l.split())) for l in open('cues.txt')];E=[c[1] for c in C];C=[c[0] for c in C];L=float(open('end.txt').read());N=int(L*SR);N+=-N%6000;t=np.arange(N)/SR
rng=np.random.default_rng(4)
ss=lambda a,b,x:(lambda u:u*u*(3-2*u))(np.clip((x-a)/(b-a),0,1))
def env(*p):return np.interp(t,[a for a,_ in p],[b for _,b in p])
def band(n,lo,hi):  # smooth noise between two pitches
  F=np.fft.rfft(rng.standard_normal(n));f=np.fft.rfftfreq(n,1/SR);F*=np.exp(-(lo/np.maximum(f,1))**4)*np.exp(-(f/hi)**2);x=np.fft.irfft(F,n);return x/np.abs(x).max()
out=np.zeros((N,2))
def add(x,g=1,pan=0):out[:,0]+=x*g*(1-max(pan,0));out[:,1]+=x*g*(1+min(pan,0))
def note(f,e,g,bright=.35,det=.0022):
  for k,(d,p) in enumerate(((-det,-.35),(0,0),(det,.35))):
    v=1+.0011*np.sin(2*np.pi*(.11+.03*k)*t+k);ph=2*np.pi*np.cumsum(f*(1+d)*v)/SR+k*2
    x=sum(np.sin(h*ph+h)*bright**(h-1)/h for h in range(1,6) if f*h<9000);add(x*e*(.8+.2*np.sin(2*np.pi*(.07+.02*k)*t+k*1.7)),g,p)
stop=C[11]+.3;tc=E[13]+.45;sh=C[14]+1.3;burst=C[15]-.25
# 1 the star: a low open fifth in D
e=env((0,0),(4,1),(C[3],1),(C[4],.7),(stop,.7),(stop+2.2,0));note(36.7,e,.16,.6);note(73.4,e,.11,.45);note(110,e*env((0,0),(C[1],0),(C[1]+4,1),(L,1)),.055,.4)
# 2 each fuel adds a higher, faster hum
for c,f,g in zip([C[3]+3,C[4]+1.5,C[5],C[6],C[7],C[8]],[146.8,174.6,220,261.6,329.6,440],[.050,.046,.042,.036,.031,.026]):
  e=ss(c-.4,c+1.6,t)*(1-ss(stop,stop+1.4,t));note(f,e*(.75+.25*np.sin(2*np.pi*(f/146.8)**1.6*1.1*t)),g,.3)
e=ss(C[3]+1,C[4],t)*(1-ss(stop-.2,stop+1.6,t));fire=band(N,90,900);add(fire*e*(.6+.4*ss(C[8],E[10],t)),.13,-.2);add(np.roll(fire,7919)*e,.11,.2)
dive=C[3]+.9;e=ss(dive-1.5,dive+1.8,t)*(1-ss(dive+2,dive+4.5,t));add(band(N,120,2600)*e,.26)
# 3 iron: nearly nothing, one heartbeat-slow tone
e=ss(C[12]-.6,C[12]+1,t)*(1-ss(tc-.7,tc-.05,t));note(49,e,.12,.3)
def hit(at,g,f0,f1,dec,n=.0):
  i=int(at*SR);m=min(N-i,int(6*SR));u=np.arange(m)/SR;f=f1+(f0-f1)*np.exp(-u*9);x=np.sin(2*np.pi*np.cumsum(f)/SR)*np.exp(-u/dec)*(1-np.exp(-u*400));x=np.tanh(1.6*x)
  if n:b=band(m,40,3000);x+=n*b*np.exp(-u/(dec*.45))
  out[i:i+m]+=(x*g)[:,None]
hit(tc,.62,95,29,1.1,.35)
e=ss(tc+.1,tc+.8,t)*(1-ss(burst+.5,burst+1.5,t));add(band(N,60,700)*e*(.5+.6*ss(sh,burst,t)),.30)
hit(burst,.80,120,27,2.2,1.0)
e=ss(burst,burst+.25,t)*np.exp(-np.clip(t-burst,0,None)/3.2);add(band(N,35,480)*e,.42,-.15);add(band(N,35,480)*e,.42,.15)
# 4 after: a wide, slow chord
def chord(a,b,fs,g,i=2.5,o=2.5):
  e=ss(a,a+i,t)*(1-ss(b-o,b,t))
  for k,f in enumerate(fs):note(f,e,g/(1+.35*k),.28)
chord(C[15]+1.5,C[16]+1,[73.4,110,146.8,220,293.7],.060)
chord(C[16]-.5,C[17]+.5,[65.4,98,155.6],.058)
chord(C[17]-.8,C[19]+.6,[73.4,110,174.6,261.6],.052)
e=ss(C[17],C[17]+1,t)*(1-ss(C[18]+1,E[18]+1,t));add(np.sin(2*np.pi*880*t)*np.clip(np.sin(2*np.pi*3*t),0,1)**14*e,.012,.3)
# sinking pitch as the light fails
a,b=C[19]-.3,E[19]+.4;f=196*2**(-2.6*ss(a,b,t)**1.4);e=ss(a,a+1,t)*(1-ss(b-.6,b+.5,t));add(np.sin(2*np.pi*np.cumsum(f)/SR)*e,.055);add(np.sin(2*np.pi*np.cumsum(f*1.4983)/SR)*e,.03,.3)
hit(E[19]+.3,.5,60,27,2.0)
chord(C[20]-.5,C[23]+.5,[36.7,73.4,110,164.8,220,329.6],.075,3)
chord(C[23]-.5,C[24]+.3,[73.4,146.8,220,277.2],.042,1.5)
chord(C[24]-.5,C[25]+.2,[98,146.8,196,246.9,293.7],.050,1.5,1.5)
e=ss(C[25]-1,C[26]+1.3,t)**2*(1-ss(C[26]+1.6,C[26]+2.6,t));add(band(N,30,420)*e,.34);note(36.7,ss(C[25]-1,C[25]+2,t)*(1-ss(C[26]+1.5,C[26]+3,t)),.2,.6)
e=ss(C[26]+2.6,C[26]+4,t)*(1-ss(E[26]-2,E[26],t));note(587.3,e,.016,.1)
note(36.7,ss(C[27]-1,C[27]+1,t)*(1-ss(L-3.5,L-.2,t)),.13,.5)
# a big room
m=int(3.6*SR);u=np.arange(m)/SR;wet=[]
for c in(0,1):
  ir=rng.standard_normal(m)*np.exp(-u/.75);ir*=1-np.exp(-u*60);F=np.fft.rfft(ir);f=np.fft.rfftfreq(m,1/SR);ir=np.fft.irfft(F*np.exp(-(f/3200)**2),m);ir/=np.sqrt((ir**2).sum());n=-(-(N+m)//65536)*65536;wet.append(np.fft.irfft(np.fft.rfft(out[:,c],n)*np.fft.rfft(ir,n),n)[:N])
mix=out*.75+np.stack(wet,1)*.42
# silence in the instant before the core goes
mix*=(1-.92*ss(tc-.75,tc-.25,t)*(1-ss(tc-.02,tc+.0,t)))[:,None]
voice=np.zeros(N)
if len(sys.argv)>1:
  import subprocess
  clip=lambda k:np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',f'voice/{k}.flac','-f','f32le','-'],capture_output=True,check=True).stdout,'<f4')
  for k in range(len(C)):
    w=clip(k)[::2];i=int(C[k]*SR);voice[i:i+len(w)]+=w[:N-i]
  a=np.abs(voice);w=int(.25*SR);c=np.cumsum(np.concatenate([np.zeros(w),a,np.zeros(w)]));lev=(c[2*w:]-c[:-2*w])[:N]/(2*w);duck=.74*(1-.60*np.clip(lev/.022,0,1));mix*=duck[:,None]
  n=-(-(N+m)//65536)*65536;wv=np.fft.irfft(np.fft.rfft(voice,n)*np.fft.rfft(ir,n),n)[:N];mix+=(voice+.045*wv)[:,None]*1.0
mix=np.tanh(mix*1.02)/1.02
mix*=(ss(0,.3,t)*(1-ss(L-.6,L-.02,t)))[:,None]
print('peak %.2f'%np.abs(mix).max());w=wave.open('mix.wav','wb');w.setnchannels(2);w.setsampwidth(2);w.setframerate(SR);w.writeframes((np.clip(mix,-1,1)*32000).astype('<i2').tobytes());w.close()
