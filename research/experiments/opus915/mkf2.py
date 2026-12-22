s=open('gf.cpp').read()
def R(a,b,n=1):
    global s
    c=s.count(a);assert c==n,(c,a[:90]);s=s.replace(a,b)
R('if(GC+GR+GI>0&&N>=50)','if((GC+GR+GI+GL>0||(FQ&&!CP))&&N>=50)')
R('FS=ev("FS",2);static int FQ=ev("FQ",0);','FS=ev("FS",2),AD=ev("AD",0);static int FQ=ev("FQ",0),CP=ev("CP",0),FEV=ev("FEV",2048);')
i=s.index('static void aim(const State&s,double unit){');j=s.index('double c=0;int j=0;',i)
s=s[:i]+'''static void aim(const State&s,double unit){
 double w[505],z=0;for(int u=0;u<N;u++){int v=s.at(s.pos[u]+1);double x=0;if(v>=0){if(CP){uint32_t e=s.link[u];x=res[u]+bid[v]-(e&524287)*.001*s.invQG+(e>>19)*.000002;}else x=-odds[u][v];}
  z+=w[u]=FF+min(1.,max(0.,x*FS/unit));}
 '''+s[j:]
s=s.replace('guided&&int(r>>60)<FQ','(guided||CP)&&int(r>>60)<FQ').replace('guided&&int(a>>60)<FQ','(guided||CP)&&int(a>>60)<FQ')
R('if((iters&2047)==0&&guided&&FQ)aim(s,scal);','if(!(iters&(FEV-1))&&(guided||CP)&&FQ)aim(s,scal);')
R('   layers=frac<.44?12:12;','   static double lastB=0;static int lay=6;if(AD&&!(iters&32767)){if(BEST_F>lastB+1e-9)lay=6;else lay=min(16,lay+2);lastB=BEST_F;}layers=AD?lay:12;')
open('gf2.cpp','w').write(s)
