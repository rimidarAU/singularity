static float Shot(float t){if(t>900){DrawHole(A,1,(Hole){18,1.445f,.50f,-.20f,.52f,.66f,.06f,1,0,.62f,119.4f,1.4f,0});return 1;}float fade=ss(0,1.6f,t);
 float dive=C[3]+.9f, in=dive+2.6f;            // through the surface
 float tc=E[13]+.45f;                          // the core lets go: .45 s, as in life
 float sh=C[14]+1.3f, burst=C[15]-.25f;
 if(t<in+.8f){float a=1-ss(in-.6f,in+.7f,t);float ap=ss(0,C[1]+1.5f,t);float R=expf(mix(logf(.006f),logf(.60f),ap))*(1+.03f*cl((t-C[1])/20))*(1+.004f*sinf(t*2.6f));float dv=ss(dive-1.5f,in,t);dv*=dv;R*=expf(dv*3.0f);
  Sky(A,a*(1-dv),.5f+.004f*t,.1f,.6f-.05f*ap);DrawStar(A,a,(Star){.34f*ap*(1-ss(dive-2,in-1,t)),0,R,t+5,1.15f,.38f,.62f,1.30f,4.2f,0});}
 if(t>in-.6f&&t<tc+.6f){float a=ss(in-.6f,in+.7f,t)*(1-ss(tc+.34f,tc+.62f,t));float d=.05f+.010f*(t-in);for(int k=4;k<9;k++)d+=.92f*ss(C[k]-(k>4?.2f:-.6f),C[k]+(k>4?1.0f:2.6f),t);
  d+=.62f*ss(C[9],C[12],t)-.010f*(t-in>30?t-in-30:0);float fire=1-.94f*ss(C[11],C[11]+2.6f,t);fire*=1-.25f*ss(C[11]-1,C[11],t)*ns(t*7,1,1);
  float core=powf(2,.55f-1.9f*(6.12f-d));core=core>.52f?.52f:core;float u=cl((t-tc)/.45f);core*=1-.985f*powf(u,1.8f);Shells(A,a,d,t,fire,core);}
 if(t>tc&&t<burst+2.2f){float a=ss(tc+.22f,tc+.5f,t)*(1-ss(burst+.2f,burst+1.4f,t));float s=t>sh?.014f+.26f*ss(sh,burst,t)+3.2f*powf(ss(burst-.35f,burst+.9f,t),1.6f):0;
  Infall(A,a,t,(t-tc)*1.5f+.9f*ss(tc,tc+.6f,t),.0078f,s,.30f+.55f*ss(tc,tc+.5f,t)+.25f*ss(sh,burst,t));}
 if(t>burst&&t<C[16]+.6f){float u=t-burst,a=ss(burst+.2f,burst+1.2f,t)*(1-ss(C[16]-1.4f,C[16]+.2f,t));Sky(A,a*ss(1,4,u)*.9f,1.4f+.004f*t,.1f,.6f);Nova(A,a,.34f+1.15f*(1-expf(-u/4.6f)),t,1.0f+2.6f*expf(-u/1.3f),.25f+.018f*u);
  float w=ss(burst+.1f,burst+.7f,t)*expf(-(u>.6f?u-.6f:0)*4.f)*3*(1-ss(.9f,1.6f,u));for(int i=0;i<3*W*H;i++)A[i]+=w;}
 if(t>C[16]-1.2f&&t<C[17]+.4f){float a=ss(C[16]-1.2f,C[16]+.4f,t)*(1-ss(C[17]-1.3f,C[17]+.2f,t));float p=1-ss(C[16]+1.5f,E[16]+.5f,t);p*=1-.3f*ss(C[16]+1,C[16]+2,t)*ns(t*5,3,1);Sky(A,a,2.3f+.004f*t,.05f,.6f);if(p>.004f)DrawStar(A,a*cl(p*6),(Star){.30f,0,.30f,t,.85f*p,1.25f,.34f,.085f,2.4f,0});}
 // the leftover core, and everything that follows from it
 float h0=C[17]-1.3f,sun0=C[24]-.7f,in2=C[25]-.9f;
 if(t>h0&&t<sun0+1.2f){float a=ss(h0,h0+1.5f,t)*(1-ss(sun0,sun0+1.1f,t));float R=2.75f-.45f*ss(C[18]-.3f,E[18],t);float u=ss(E[18]-.3f,E[19]-.2f,t);R=1+(R-1)*powf(1-u,1.7f);
  float g=1-1/R,g0=1-1/2.75f;float x=g/g0;float gas=ss(C[21]+.3f,E[21]-1,t);float far=ss(C[23]-.2f,E[23]+.6f,t);
  float move=ss(C[20],C[21]+3,t);DrawHole(A,a,(Hole){18*expf(far*2.3f),mix(1.33f,1.44f,move),mix(.30f,.50f,move),-.20f*move,.30f+.006f*(t-h0),mix(.34f,.12f,ss(C[19],E[19],t))*(1-far*.4f),0,R,.95f*x*x,gas*.62f,t,1.5f,cl(1.15f*x-.15f)});}
 if(t>sun0&&t<in2+1.2f){float a=ss(sun0,sun0+1.1f,t)*(1-ss(in2-.55f,in2+.25f,t));Sky(A,a*.8f,4+.004f*t,.1f,.6f);DrawStar(A,a,(Star){.32f,0,.20f,t,1.25f,1.2f,.80f,.50f,6.5f,0});}
 if(t>in2&&t<C[26]+3){float a=ss(in2+.2f,in2+1.2f,t)*(1-ss(C[26]+.5f,C[26]+2.5f,t));float u=cl((t-in2)/(C[26]+1.5f-in2));u=u*u*(1.6f-.6f*u);DrawHole(A,a,(Hole){1.04f+15*powf(1-u,1.6f),1.05f,mix(.55f,1.0f,u),-.2f,2.2f+.01f*t,.0f,0,1,0,.40f,t,1.2f,1});}
 if(t>C[26]&&t<C[27]+1.2f){float a=ss(C[26]+1.3f,C[26]+3.4f,t)*(1-ss(E[26]-1.4f,C[27]+.9f,t));Infall(A,a,t,.22f*(t-C[26]),.0030f,0,.16f);
  ROWS{float*o=A+3*W*j;float py=PY(j);COLS{float px=PX(i);float r2=px*px+py*py;float v=2.5f*expf(-r2*4.5e4f)+.00012f/(r2+.0009f);OUT(v,v,v*1.08f)}}}
 return fade;}
