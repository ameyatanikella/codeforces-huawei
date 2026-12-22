from pathlib import Path
import sys,re
s=Path(sys.argv[1]).read_text()
def R(a,b,n=1):
    global s
    c=s.count(a);assert c==n,(c,a[:90]);s=s.replace(a,b)
R('static float odds[505][505];static bool guided;\n','''static float odds[505][505];static bool guided;
static double GL=ev("GL",.7),GK=ev("GK",1);
static inline double owed(int x,int y,double d){return guided?d*(1-GL)-GL*GK*odds[x][y]:d;}
''')
R('loss[k]=res[u]+bid[v]-(e&524287)*slope+(e>>19)*.000002;','loss[k]=owed(u,v,res[u]+bid[v]-(e&524287)*slope+(e>>19)*.000002);')
R('  double z=rr[u]+bb[v]-(e&524287)*slope+(e>>19)*.000002;\n','  if(u==N||v==N)return 0;\n  double z=owed(u,v,rr[u]+bb[v]-(e&524287)*slope+(e>>19)*.000002);\n')
a=s.index('  const float a=st?relief.rf[i]*es:0;');b=s.index('  o[N]=0;\n',a)
s=s[:a]+'''  const uint32_t*q=junction[i];int*o=dues[i];const float ga=guided?1-GL:1,gb=guided?GL*GK*es:0,ra=relief.rr[i]*es,rs=res[i]*es,hu=relief.hurdle*es;
  float bb[512],bs[512];for(int j=0;j<N;j++)bb[j]=relief.bb[j]*es,bs[j]=bid[j]*es;
  for(int j=0;j<N;j++){
   float v=int(q[j]&524287)*sf-int(q[j]>>19)*rf,od=gb*odds[i][j],z=st?ga*(ra+bb[j]-v)-od-hu:0;z=z>0?z:0;z=z<li?z:li;
   float k=ga*(rs+bs[j]-v)-od;k=k>0?k:0;k=k<32000?k:32000;
   o[j]=(int(v+st*z+4e4f+.5f)-40000&65535)|int(k)<<16;
  }
'''+s[b:]
R('double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001)-res[x]-bid[y];','double z=-owed(x,y,res[x]+bid[y]-(e&524287)*.001*s.invQG+.002*((e>>19)*.001));')
R('return (res[x]+bid[y]-(q&524287)*.001*s.invQG+(q>>19)*.000002)/scal;','return owed(x,y,res[x]+bid[y]-(q&524287)*.001*s.invQG+(q>>19)*.000002)/scal;',2)
R('      return res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002;','      return owed(x,y,res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002);')
R('v-max(v,BESTV[a])-gammaX*bid[b],a','-owed(a,b,max(v,BESTV[a])+gammaX*bid[b]-v),a')
Path(sys.argv[2]).write_text(s)
