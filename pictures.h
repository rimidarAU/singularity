// the star cut open: layers around the iron, in the film's colours
static void Cut(float t){static const float RB[8]={1.f,.80f,.665f,.545f,.435f,.325f,.215f,0};
 DrawStar(A,1,(Star){0,0,1.0f,t,.85f,1.25f,.25f,.055f,2.4f,0});
 ROWS{float*o=A+3*W*j;float y=PY(j);for(int i=0;i<W;i++){float x=PX(i),r=sqrtf(x*x+y*y)+1e-5f;float ed=.8660f*x-.5f*fabsf(y); // distance inside the wedge
  float in=cl(ed*H*.5f+.5f);if(in<=0||r>1)continue;int k=0;while(k<6&&r<RB[k+1])k++;float hi=RB[k],lo=RB[k+1],u=(r-lo)/(hi-lo);
  float w=f3(x*4,y*4,k*5.f),n=f5(x*6.5f+w*2,y*6.5f+w*1.5f,k*7.f+2),f=rg(f3(x*13+w*4,y*13,k*3.f+1));float R,G,B;
  if(k<6){static const float PC[6][3]={{.95f,.115f,.045f},{1.0f,.27f,.035f},{1.0f,.55f,.07f},{1.0f,.56f,.36f},{.74f,.76f,.90f},{.20f,.42f,1.25f}};const float*c=PC[k];float l=.10f+.62f*sq(cl(n*1.8f-.42f))+.26f*f*f*f;l*=.92f;R=l*c[0];G=l*c[1];B=l*c[2];
   float hot=expf(-u*(hi-lo)*110)*.75f+expf(-u*(hi-lo)*26)*.16f;R+=hot*(c[0]*.6f+.4f);G+=hot*(c[1]*.75f+.25f);B+=hot*(c[2]*.85f+.12f);}
  else{float m=f5(x*22,y*22,4),q=.035f+.13f*m;float g=powf(r/hi,5)*.25f;R=q+g*.5f;G=q*1.02f+g*.6f;B=q*1.12f+g*.95f;}
  float sh=.72f+.28f*cl(ed*9);R*=sh;G*=sh;B*=sh;float rim=expf(-sq(ed*H*.5f/3.2f))*.8f;R+=rim;G+=rim*.8f;B+=rim*.6f;
  o[3*i]=mix(o[3*i],R,in);o[3*i+1]=mix(o[3*i+1],G,in);o[3*i+2]=mix(o[3*i+2],B,in);}}}
static float Shot(float t){int k=(int)t;
 if(k==0)DrawStar(A,1,(Star){0,0,1.0f,21,1.15f,.38f,.62f,1.30f,4.2f,0});
 if(k==1)DrawStar(A,1,(Star){0,0,1.0f,132,.95f,1.35f,.80f,.30f,6.5f,0});
 if(k==2)Cut(88);
 if(k==3){Sky(A,.9f,1.75f,.1f,.6f);Nova(A,1,1.12f,84.5f,1.55f,.33f);}
 if(k==4)DrawHole(A,1,(Hole){15,.98f,.41f,-.12f,2.9f,.67f,0,1,0,.36f,137,1.1f,1});
 if(k==5)DrawHole(A,1,(Hole){18,1.445f,.33f,-.20f,.52f,.37f,.20f,1,0,.62f,119.4f,1.4f,0});
 return 1;}
