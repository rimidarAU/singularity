# draws the still pictures into the folder you name: python3 pictures.py out
import subprocess,sys,os
from PIL import Image
D=sys.argv[1];os.makedirs(D,exist_ok=True)
def go(prog,k,w,h,name,crop=None,size=None,**save):
  p=subprocess.run([prog,str(w),str(h),'24','cues.txt','at',str(k)],capture_output=True,check=True).stdout;i=Image.frombytes('RGB',(w,h),p)
  if crop:i=i.crop(crop)
  if size:i=i.resize(size,Image.LANCZOS)
  i.save(os.path.join(D,name),**(save or dict(quality=86,optimize=True,progressive=True)))
P='./pictures'
go(P,0,2400,2400,'star.jpg',size=(1400,1400));go(P,1,1600,1600,'sun.jpg',size=(800,800));go(P,2,2400,2400,'cut.jpg',size=(1400,1400))
go(P,3,3240,1500,'nova.jpg',crop=(840,0,3240,1500));go(P,4,2400,1500,'above.jpg');go(P,5,3600,2250,'hero.jpg',size=(2400,1500))
go('./film',901,2560,1440,'poster.jpg',quality=88,optimize=True)
