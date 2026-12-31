// The film, drawn from scratch. Usage: film W H fps cues.txt first count > rgb24
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define PI 3.14159265f
#define IN static inline __attribute__((always_inline))
static int W,H; static float FPS; static float C[64],E[64]; static int NC;
typedef struct{float x,y,z;}V; typedef struct{float r,g,b;}K;
IN float mix(float a,float b,float t){return a+(b-a)*t;}
IN float cl(float x){return x<0?0:x>1?1:x;}
IN float ss(float a,float b,float x){float t=cl((x-a)/(b-a));return t*t*(3-2*t);}
IN float sq(float x){return x*x;}
IN float hh(int x,int y,int z){unsigned n=(unsigned)x*374761393u+(unsigned)y*668265263u+(unsigned)z*2147483647u*3u+(unsigned)z*1274126177u;n=(n^(n>>13))*1274126177u;n^=n>>16;return (float)(int)(n&0xffffff)*(1.f/16777216.f);}
IN float ns(float x,float y,float z){float a=floorf(x),b=floorf(y),c=floorf(z);int i=(int)a,j=(int)b,k=(int)c;x-=a;y-=b;z-=c;
 x=x*x*x*(x*(x*6-15)+10);y=y*y*y*(y*(y*6-15)+10);z=z*z*z*(z*(z*6-15)+10);
 return mix(mix(mix(hh(i,j,k),hh(i+1,j,k),x),mix(hh(i,j+1,k),hh(i+1,j+1,k),x),y),mix(mix(hh(i,j,k+1),hh(i+1,j,k+1),x),mix(hh(i,j+1,k+1),hh(i+1,j+1,k+1),x),y),z);}
IN float f3(float x,float y,float z){return .5714f*ns(x,y,z)+.2857f*ns(x*2.03f+7,y*2.03f+3,z*2.03f+1)+.1429f*ns(x*4.1f+3,y*4.1f+9,z*4.1f+5);}
IN float f5(float x,float y,float z){return .53f*ns(x,y,z)+.255f*ns(x*2.03f+7,y*2.03f+3,z*2.03f+1)+.12f*ns(x*4.1f+3,y*4.1f+9,z*4.1f+5)+.06f*ns(x*8.3f+3,y*8.3f+2,z*8.3f+8)+.035f*ns(x*16.7f+1,y*16.7f+4,z*16.7f+2);}
IN float rg(float n){n=1-fabsf(2*n-1);return n*n;}
static float *A,*B2; // frame, spare (linear rgb)
#define PX(i) ((2*(i)+1-W)/(float)H)
#define PY(j) ((H-2*(j)-1)/(float)H)
#define ROWS _Pragma("omp parallel for schedule(dynamic,8)") for(int j=0;j<H;j++)
#define COLS _Pragma("omp simd") for(int i=0;i<W;i++)
#define OUT(R,G,B) {o[3*i]+=a*(R);o[3*i+1]+=a*(G);o[3*i+2]+=a*(B);}

// ---- sky: stars and faint dust in a direction
IN float dots(float x,float y,float z,float n,float s,float cut){float a=floorf(x*n),b=floorf(y*n),c=floorf(z*n);int i=(int)a,j=(int)b,k=(int)c;
 float h=hh(i,j,k+91);float u=a+.3f+.4f*hh(i+17,j,k),v=b+.3f+.4f*hh(i,j+31,k),w=c+.3f+.4f*hh(i,j,k+57);
 float l=n/sqrtf(u*u+v*v+w*w);float d=sq(u*l-x*n)+sq(v*l-y*n)+sq(w*l-z*n);float off=fabsf(1/l-1);
 float e=cl((h-cut)/(1-cut));return (h>cut&&off<.6f/n?1.f:0.f)*(.15f+3*e*e*e*e)*expf(-d/(s*s*n*n));}
IN K sky(float x,float y,float z,float s){float a=dots(x,y,z,22,s*1.25f,.955f)*1.3f,b=dots(y,z,x,52,s*.85f,.93f)*.6f,c=dots(z,x,y,110,s*.7f,.86f)*.20f;
 float band=expf(-sq(.55f*x+.8f*y-.25f*z)*7);float d=f3(x*3+5,y*3,z*3);float e=f3(x*9,y*9+4,z*9);float m=band*cl(d*1.9f-.55f)*(.4f+.8f*e);
 K k={a*1.0f+b*.8f+c+.040f*m,a*.86f+b*.9f+c+.030f*m,a*.74f+b*1.15f+c+.032f*m};return k;}
static void Sky(float *f,float a,float yaw,float pitch,float fov){float cy=cosf(yaw),sy=sinf(yaw),cp=cosf(pitch),sp=sinf(pitch),s=1.5f*fov/H;
 ROWS{float*o=f+3*W*j;float py=PY(j)*fov;COLS{float px=PX(i)*fov,l=1/sqrtf(px*px+py*py+1);float x=px*l,y=py*l,z=l;float y1=y*cp-z*sp,z1=y*sp+z*cp;float x2=x*cy+z1*sy,z2=z1*cy-x*sy;K k=sky(x2,y1,z2,s);OUT(k.r,k.g,k.b)}}}

// ---- a star seen from outside. mask: hides sky behind it
typedef struct{float cx,cy,R,t,power,cr,cg,cb,rough,flow;}Star;
static void DrawStar(float*f,float a,Star S){float aa=2.f/(H*S.R);
 ROWS{float*o=f+3*W*j;float py=(PY(j)-S.cy)/S.R;COLS{float px=(PX(i)-S.cx)/S.R;float r2=px*px+py*py,r=sqrtf(r2);
  float z=sqrtf(r2<1?1-r2:0.f);float ca=cosf(S.t*.02f),sa=sinf(S.t*.02f);float x=px*ca+z*sa,zz=z*ca-px*sa,y=py;
  float k=S.rough,w=f3(x*k*.6f,y*k*.6f,zz*k*.6f+S.t*.05f);
  float n=f5(x*k*1.6f+w*2.6f,y*k*1.6f+w*2.2f,zz*k*1.6f+S.t*.10f);
  float g=rg(f3(x*k*5+w*3,y*k*5,zz*k*5+S.t*.22f));
  float h=cl(.12f+1.5f*(n-.28f))*.75f+.32f*g; h=h*h*1.5f;
  float limb=.28f+.72f*powf(z+1e-4f,.55f);float in=1-ss(1-aa,1+aa,r);
  float hot=h*limb*S.power;
  float R=hot*(S.cr+.25f*h),G=hot*(S.cg+.30f*h*S.cg),B=hot*(S.cb+.30f*h*S.cb);
  float th=atan2f(py,px+1e-6f),ct=px/(r+1e-5f),st=py/(r+1e-5f);float d=r-1>0?r-1:0.f;
  float str=f3(ct*5+3,st*5+3,S.t*.08f-d*1.2f)*.8f+.6f*f3(ct*17,st*17,S.t*.15f-d*2.5f)*.7f;
  float cor=(1-in)*S.power*(.42f*expf(-d*9)+.17f*expf(-d*2.6f)*(.35f+1.6f*str*str)+.018f/(.25f+d*d*1.4f));
  float bg=1-in; o[3*i]*=mix(1,bg,a);o[3*i+1]*=mix(1,bg,a);o[3*i+2]*=mix(1,bg,a);
  OUT(R*in+cor*S.cr,G*in+cor*S.cg,B*in+cor*S.cb)}}}

// ---- falling through the shells. depth: which shell fills the view (0 hydrogen .. 5 silicon, 6 iron)
static const float SH[7][3]={{.95f,.115f,.045f},{1.0f,.27f,.045f},{1.0f,.50f,.10f},{1.0f,.70f,.42f},{.86f,.86f,.92f},{.34f,.58f,1.25f},{.25f,.26f,.3f}};
static void Shells(float*f,float a,float depth,float t,float fire,float core){const float D=1.9f;
 ROWS{float*o=f+3*W*j;float py=PY(j);COLS{float px=PX(i);float wob=.05f*(f3(px*1.5f+9,py*1.5f,t*.12f)-.5f);float r=sqrtf(px*px+py*py)+1e-5f;
  float ct=px/r,st=py/r;float lg=log2f(r);
  float s=depth-(lg-.55f)/D+wob; // shell coordinate, grows inward
  float warp=f3(ct*2.2f+4,st*2.2f+s*1.4f,t*.10f)-.5f;
  float s2=s+.16f*warp;float q=floorf(s2);float u=s2-q;q=q<0?0:q>5?5:q;int qi=(int)q;
  float R=SH[0][0],G=SH[0][1],B=SH[0][2],R1=SH[1][0],G1=SH[1][1],B1=SH[1][2];
#define L(k) R=qi==k?SH[k][0]:R;G=qi==k?SH[k][1]:G;B=qi==k?SH[k][2]:B;R1=qi==k?SH[k<5?k+1:5][0]:R1;G1=qi==k?SH[k<5?k+1:5][1]:G1;B1=qi==k?SH[k<5?k+1:5][2]:B1;
  L(0)L(1)L(2)L(3)L(4)L(5)
  float z=s2*3.4f;float n=f5(ct*3.2f+z*.5f+warp*2,st*3.2f-z*.3f,z*1.5f-t*.25f);
  float fil=rg(f3(ct*7+warp*4,st*7+z*.4f,z*2.3f-t*.4f));float fine=rg(f3(ct*22,st*22,z*5-t*.6f));
  float body=.035f+.75f*sq(cl(n*1.9f-.55f))+.34f*fil*fil*fil+.10f*fine*n;
  float ao=(q>0?1.f:0.f);float edge=expf(-sq((1-u)*22))*.95f+expf(-(1-u)*6)*.38f+ao*(expf(-sq(u*30))*.95f+expf(-u*11)*.40f); // burning at the foot of each shell
  float lit=body*(.45f+.75f*u*u);
  float cen=expf(-r*r*5)*(.30f+.25f*n);
  float vig=1-.35f*ss(.6f,1.9f,r);
  float r1=(lit*R+edge*(.5f*R+.5f*R1)+cen*R1)*vig*fire,g1=(lit*G+edge*(.5f*G+.5f*G1)+cen*G1)*vig*fire,b1=(lit*B+edge*(.5f*B+.5f*B1)+cen*B1)*vig*fire;
  // iron ball
  float rr=r/core;float in=1-ss(1-2.5f/(H*core),1+2.5f/(H*core),rr);float zz=sqrtf(rr<1?1-rr*rr:0.f);float X=px/core,Y=py/core;
  float m=f5(X*3+2,Y*3,zz*3+t*.02f),m2=f5(X*11,Y*11+3,zz*11);float cr=rg(f3(X*4+m*2,Y*4,zz*4+5));
  float base=.030f+.10f*m*m2;float rim=powf(1-zz,2.6f)*fire;float hot=cr*cr*cr*cr*cr*.55f*fire;float lam=cl(.35f*X+.5f*Y+.7f*zz)*.8f+.12f;
  float ir=base*lam*2.4f+rim*.9f+hot,ig=base*lam*2.45f+rim*.95f+hot*.36f,ib=base*lam*2.7f+rim*1.15f+hot*.12f;
  OUT(mix(r1,ir,in),mix(g1,ig,in),mix(b1,ib,in))}}}

// ---- the collapse: matter streaming in on a dot, then the shock coming out
static void Infall(float*f,float a,float t,float rate,float core,float shock,float heat){
 ROWS{float*o=f+3*W*j;float py=PY(j);COLS{float px=PX(i);float r=sqrtf(px*px+py*py)+1e-5f,ct=px/r,st=py/r,lg=log2f(r);
  float n=f3(ct*26,st*26,lg*1.1f+rate),m=f3(ct*70+3,st*70,lg*1.6f+rate*1.4f),b=f3(ct*3,st*3+5,lg*1.3f+rate*.6f);
  float v=(.05f+1.5f*powf(n,5)+.9f*powf(m,6))*(.35f+1.5f*b*b);float g=heat*v*(.55f+.9f/(1+r*r*6));
  float R=g*.95f,G=g*.42f,B=g*.17f;
  float glow=.0011f/(r*r+.0009f)+.012f/(r+.04f);R+=glow*.75f*heat;G+=glow*.85f*heat;B+=glow*1.15f*heat;
  float d=(r-shock)+.05f*shock*(f3(ct*4,st*4,t)-.5f)*2;float w=.035f+.10f*shock;float sh=shock>0.001f?(expf(-sq(d/w))*2.6f+(d<0?expf(d/(.55f*shock+.02f))*1.3f:0.f)):0.f;
  sh*=.55f+.9f*f3(ct*9+2,st*9,lg*2-t*2);R+=sh*.95f;G+=sh*1.0f;B+=sh*1.25f;
  float in=1-ss(core-1.5f/H,core+1.5f/H,r);R=mix(R,2.2f,in);G=mix(G,2.4f,in);B=mix(B,2.9f,in);
  OUT(R,G,B)}}}

// ---- supernova: light gathered through an expanding ragged shell
#define NB 32
static void Nova(float*f,float a,float R,float t,float bright,float spin){int w=W/2,h=H/2;static float*q;if(!q)q=malloc(sizeof(float)*3*w*h);float cs=cosf(spin),sn=sinf(spin);
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<h;j++)for(int i0=0;i0<w;i0+=NB){float r[NB]={0},g[NB]={0},b[NB]={0},T[NB];for(int k=0;k<NB;k++)T[k]=1;float py=(h-2*j-1)/(float)h;int n=w-i0<NB?w-i0:NB;const int M=88;
  for(int s=0;s<M;s++){
   #pragma omp simd
   for(int k=0;k<NB;k++){float px=(2*(i0+k)+1-w)/(float)h;float jit=hh(i0+k,j,7)-.5f;float z=(-1+2*(s+.5f+jit*.9f)/M)*1.25f;float x=px/R,y=py/R;
    float X=x*cs+z*sn,Z=z*cs-x*sn;float rr=sqrtf(X*X+y*y+Z*Z)+1e-4f;float ux=X/rr,uy=y/rr,uz=Z/rr;
    float big=f3(ux*1.7f+3,uy*1.7f+1,uz*1.7f);float lump=f3(ux*4.6f,uy*4.6f+3,uz*4.6f+t*.03f);float sr=.66f+.62f*(big-.5f)+.26f*(lump-.5f);
    float d=(rr-sr);float w1=lump*1.3f;
    float spike=rg(f3(ux*9+w1,uy*9+big*2,uz*9+rr*1.6f));          // fingers reaching outward
    float web=rg(f5(X*5.2f+w1,y*5.2f+big*2,Z*5.2f));float fine=rg(f3(X*15+big*3,y*15+lump*3,Z*15));
    float web4=web*web*web*web;web4*=web4;web4*=web4*web;float sp4=spike*spike*spike*spike;sp4*=sp4*sp4;
    float shell=expf(-sq(d/(.05f+.10f*spike)));float inner=(d<0?1.f:0.f)*expf(d*3.0f);
    float de=shell*(2.6f*web4+1.5f*sp4*(.3f+fine)+.004f)+inner*2.2f*web4*(.15f+1.2f*fine);
    float gasb=inner*.012f+shell*.030f*fine*fine;float rim=(d>-.03f?1.f:0.f)*expf(-sq((d-.05f)/.05f))*.030f*(.2f+fine);
    float hot=cl(1.15f-rr*1.15f);float e=bright*4.2f/M;
    float cr=.98f*de+gasb*.30f+rim*.20f,cg=mix(.21f,.60f,hot)*de+gasb*.55f+rim*.62f,cb=mix(.075f,.34f,hot)*de+gasb*1.25f+rim*1.15f;
    r[k]+=T[k]*cr*e;g[k]+=T[k]*cg*e;b[k]+=T[k]*cb*e;T[k]*=expf(-de*5.f/M);}}
  for(int k=0;k<n;k++){float*o=q+3*(w*j+i0+k);o[0]=powf(r[k],1.5f)*1.05f;o[1]=powf(g[k],1.32f)*1.35f;o[2]=powf(b[k],1.4f)*1.45f;}}
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){float x=(i-.5f)/2,y=(j-.5f)/2;x=x<0?0:x>w-1.001f?w-1.001f:x;y=y<0?0:y>h-1.001f?h-1.001f:y;int u=x,v=y;x-=u;y-=v;for(int c=0;c<3;c++){float*p=q+3*(w*v+u)+c;f[3*(W*j+i)+c]+=a*mix(mix(p[0],p[3],x),mix(p[3*w],p[3*w+3],x),y);}}}

// ---- curved spacetime (Schwarzschild, horizon radius 1): sky, a hot surface, thin gas
typedef struct{float dist,inc,fov,roll,yaw,shx,shy,R,heat,gas,t,skya,g;}Hole;
static void DrawHole(float*f,float a,Hole Q){float ci=cosf(Q.inc),si=sinf(Q.inc),cr=cosf(Q.roll),sr=sinf(Q.roll);float fo=sqrtf(1-1/Q.dist);float cyw=cosf(Q.yaw),syw=sinf(Q.yaw);
 ROWS{float*o=f+3*W*j;for(int i0=0;i0<W;i0+=NB){
  float x[NB],y[NB],z[NB],vx[NB],vy[NB],vz[NB],h2[NB],R[NB]={0},G[NB]={0},B[NB]={0},T[NB],al[NB],bz[NB],gx[3][NB]={0},gy[3][NB]={0},sf[NB]={0},gone[NB]={0};int ct[NB]={0};int n=W-i0<NB?W-i0:NB;
  #pragma omp simd
  for(int k=0;k<NB;k++){float px=((2*(i0+k)+1-W)/(float)H-Q.shx)*Q.fov,py=((H-2*j-1)/(float)H-Q.shy)*Q.fov;float X=px*cr-py*sr,Y=px*sr+py*cr;float l=1/sqrtf(X*X+Y*Y+1);
   // camera sits at (0,-dist*si.., ) looking at the centre; radial, right and up parts, scaled for a hovering camera
   float rad=-l*fo,ri=X*l,up=Y*l; // position direction e=(0,-si,ci)
   x[k]=0;y[k]=-si*Q.dist;z[k]=ci*Q.dist;vx[k]=ri;vy[k]=rad*-si+up*ci;vz[k]=rad*ci+up*si;
   float hx=y[k]*vz[k]-z[k]*vy[k],hy=z[k]*vx[k]-x[k]*vz[k],hz=x[k]*vy[k]-y[k]*vx[k];h2[k]=hx*hx+hy*hy+hz*hz;float en=sqrtf(fo*fo*l*l+(1-1/Q.dist)*h2[k]/(Q.dist*Q.dist));bz[k]=hz/en;T[k]=1;al[k]=1;}
  for(int s=0;s<230;s++){float any=0;
   #pragma omp simd reduction(+:any)
   for(int k=0;k<NB;k++){float r2=x[k]*x[k]+y[k]*y[k]+z[k]*z[k],r=sqrtf(r2);float sp=1/sqrtf(vx[k]*vx[k]+vy[k]*vy[k]+vz[k]*vz[k]);float dt=sp*r*(r<4?.045f:.085f);
    float near=Q.gas>0&&fabsf(z[k])<.6f*r?.75f:1.f;dt*=near*al[k];
    float c=-1.5f*h2[k]/(r2*r2*r);float hx=vx[k]+.5f*dt*c*x[k],hy=vy[k]+.5f*dt*c*y[k],hz=vz[k]+.5f*dt*c*z[k];
    float nx=x[k]+dt*hx,ny=y[k]+dt*hy,nz=z[k]+dt*hz;float m2=nx*nx+ny*ny+nz*nz,m=sqrtf(m2);float d=-1.5f*h2[k]/(m2*m2*m);
    vx[k]=hx+.5f*dt*d*nx;vy[k]=hy+.5f*dt*d*ny;vz[k]=hz+.5f*dt*d*nz;
    // remember where the ray meets the gas (up to three times) and the surface; colour them afterwards
    float cross=(z[k]*nz<0?1.f:0.f)*al[k];float u=z[k]/(z[k]-nz+1e-9f);float qx=mix(x[k],nx,u),qy=mix(y[k],ny,u);float q2=qx*qx+qy*qy;cross*=q2>8.f&&q2<190.f?1.f:0.f;
    int cn=ct[k];gx[0][k]=cross>0&&cn==0?qx:gx[0][k];gy[0][k]=cross>0&&cn==0?qy:gy[0][k];gx[1][k]=cross>0&&cn==1?qx:gx[1][k];gy[1][k]=cross>0&&cn==1?qy:gy[1][k];gx[2][k]=cross>0&&cn==2?qx:gx[2][k];gy[2][k]=cross>0&&cn==2?qy:gy[2][k];ct[k]=cn+(cross>0?1:0);
    float hit=(Q.R>1.0005f&&m<Q.R?1.f:0.f)*al[k];
    float dead=(m<1.012f||m>Q.dist*1.0f+30?1.f:0.f);sf[k]=hit>0?1.f:sf[k];gone[k]=(m<1.012f&&al[k]>0&&hit<.5f)?1.f:gone[k];float go=al[k];x[k]=go>0?nx:x[k];y[k]=go>0?ny:y[k];z[k]=go>0?nz:z[k];al[k]*=(1-dead)*(1-hit);any+=al[k];}
   if(any<.5f)break;}
  if(Q.gas>0)for(int c=0;c<3;c++){
   #pragma omp simd
   for(int k=0;k<NB;k++){float qx=gx[c][k],qy=gy[c][k],q=sqrtf(qx*qx+qy*qy);q=q<2.8f?2.8f:q;float om=.7071f/(q*sqrtf(q));float ph=atan2f(qy,qx+1e-9f);
    float env=ss(2.9f,3.5f,q)*(1-ss(6.0f,13.5f,q));
    const float T0=26;float p0=Q.t/T0,p1=p0+.5f;p0-=floorf(p0);p1-=floorf(p1);float w0=1-fabsf(2*p0-1),w1=1-w0;
    float a0=ph-om*(p0-.5f)*T0*1.6f,a1=ph-om*(p1-.5f)*T0*1.6f;
    float n0=f5(cosf(a0)*q*.55f+7,sinf(a0)*q*.55f,q*2.6f),n1=f5(cosf(a1)*q*.55f-9,sinf(a1)*q*.55f,q*2.6f+4);
    float l0=f3(cosf(a0)*1.3f,sinf(a0)*1.3f,q*9),l1=f3(cosf(a1)*1.3f+4,sinf(a1)*1.3f,q*9);
    float tex=w0*n0*(.5f+l0)+w1*n1*(.5f+l1);
    float de=env*cl(tex*2.6f-.75f)*Q.gas;float gg=sqrtf(1-1.5f/(q>1.6f?q:1.6f))/(1+om*bz[k]<.25f?.25f:1+om*bz[k]);
    float I=de*powf(gg,3.4f)*2.1f*powf(3.2f/q,1.15f);float tc=cl(gg*powf(3.4f/q,.55f)*.95f);float lu=.55f+.7f*tc;
    float e=T[k]*I;R[k]+=e*lu;G[k]+=e*mix(.16f,.86f,tc*tc)*lu;B[k]+=e*mix(.035f,.80f,tc*tc*tc)*lu;T[k]*=1-cl(de*.85f);}}
  if(Q.R>1.0005f){
   #pragma omp simd
   for(int k=0;k<NB;k++){float m=1/(sqrtf(x[k]*x[k]+y[k]*y[k]+z[k]*z[k])+1e-6f);float sx=x[k]*m,sy=y[k]*m,sz=z[k]*m;float ro=Q.t*.9f,cx=cosf(ro),sn=sinf(ro);float ax=sx*cx+sy*sn,ay=sy*cx-sx*sn;
    float tx=.72f+.5f*f3(ax*5,ay*5,sz*5)+.7f*rg(f3(ax*3+4,ay*3,sz*7));float mu=cl(-(vx[k]*sx+vy[k]*sy+vz[k]*sz)/sqrtf(vx[k]*vx[k]+vy[k]*vy[k]+vz[k]*vz[k]));
    float hs=sf[k]*T[k]*Q.heat*(tx*tx*.85f)*(.16f+.84f*mu);float gr=Q.g;R[k]+=hs*mix(1.0f,.50f,gr);G[k]+=hs*mix(.10f,.74f,gr);B[k]+=hs*mix(.01f,1.25f,gr);}}
  for(int k=0;k<NB;k++)T[k]*=(1-sf[k])*(1-gone[k]);
  float px1=1.5f*Q.fov/H;
  #pragma omp simd
  for(int k=0;k<NB;k++){float l=1/sqrtf(vx[k]*vx[k]+vy[k]*vy[k]+vz[k]*vz[k]);float X=vx[k]*l,Y=vy[k]*l,Z=vz[k]*l;float X1=X*cyw+Y*syw,Y1=Y*cyw-X*syw;K s=sky(X1,Z,Y1,px1);R[k]+=T[k]*s.r*Q.skya;G[k]+=T[k]*s.g*Q.skya;B[k]+=T[k]*s.b*Q.skya;}
  for(int k=0;k<n;k++){int i=i0+k;OUT(R[k],G[k],B[k])}}}}

// ---- glow, tone, grain
static void Finish(unsigned char*out,int frame,float fade){int w=W/4,h=H/4;static float*s,*t,*sum;if(!s){s=malloc(12*w*h);t=malloc(12*w*h);sum=malloc(12*w*h);}
 #pragma omp parallel for
 for(int j=0;j<h;j++)for(int i=0;i<w;i++)for(int c=0;c<3;c++){float v=0;for(int y=0;y<4;y++)for(int x=0;x<4;x++){float q=A[3*(W*(4*j+y)+4*i+x)+c];v+=q>6?6:q;}s[3*(w*j+i)+c]=v/16;}
 memset(sum,0,12*w*h);int rad[3]={H/240,H/70,H/22};float am[3]={.10f,.075f,.06f};
 for(int L=0;L<3;L++){int r=rad[L]<1?1:rad[L];for(int p=0;p<3;p++){
  #pragma omp parallel for
  for(int j=0;j<h;j++)for(int c=0;c<3;c++){float v=0;for(int i=-r;i<=r;i++)v+=s[3*(w*j+(i<0?0:i>=w?w-1:i))+c];for(int i=0;i<w;i++){t[3*(w*j+i)+c]=v/(2*r+1);int u=i+r+1,d=i-r;v+=s[3*(w*j+(u>=w?w-1:u))+c]-s[3*(w*j+(d<0?0:d))+c];}}
  #pragma omp parallel for
  for(int i=0;i<w;i++)for(int c=0;c<3;c++){float v=0;for(int j=-r;j<=r;j++)v+=t[3*(w*(j<0?0:j>=h?h-1:j)+i)+c];for(int j=0;j<h;j++){s[3*(w*j+i)+c]=v/(2*r+1);int u=j+r+1,d=j-r;v+=t[3*(w*(u>=h?h-1:u)+i)+c]-t[3*(w*(d<0?0:d)+i)+c];}}}
  for(int k=0;k<3*w*h;k++)sum[k]+=am[L]*s[k];}
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){float x=(i-1.5f)/4,y=(j-1.5f)/4;x=x<0?0:x>w-1.001f?w-1.001f:x;y=y<0?0:y>h-1.001f?h-1.001f:y;int u=x,v=y;x-=u;y-=v;float g=(hh(i,j,frame)+hh(i+999,j,frame)-1);
  float col[3];for(int c=0;c<3;c++){float*p=sum+3*(w*v+u)+c;col[c]=(A[3*(W*j+i)+c]*.92f+mix(mix(p[0],p[3],x),mix(p[3*w],p[3*w+3],x),y))*fade;}
  float mx=col[0]>col[1]?col[0]:col[1];mx=mx>col[2]?mx:col[2];float over=mx>1?(1-1/mx)*.35f:0; // very bright light goes white
  for(int c=0;c<3;c++){float q=mix(col[c],mx,over);q=q*(2.51f*q+.03f)/(q*(2.43f*q+.59f)+.14f);q=powf(cl(q),1/2.2f);q+=g*(.010f+.012f*q*(1-q));out[3*(W*j+i)+c]=(unsigned char)(cl(q)*255+.5f);}}}

#ifdef PICTURES
#include "pictures.h"
#else
#include "shots.h"
#endif
int main(int c,char**v){W=atoi(v[1]);H=atoi(v[2]);FPS=atof(v[3]);FILE*q=fopen(v[4],"r");while(fscanf(q,"%f %f",&C[NC],&E[NC])==2)NC++;fclose(q);
 A=malloc(12*W*H);unsigned char*o=malloc(3*W*H);int one=!strcmp(v[5],"at");
 int first=one?0:atoi(v[5]),n=one?c-6:atoi(v[6]);for(int k=0;k<n;k++){float t=one?atof(v[6+k]):(first+k)/FPS;memset(A,0,12*W*H);float fade=Shot(t);Finish(o,(int)(t*FPS),fade);fwrite(o,3,W*H,stdout);}}
