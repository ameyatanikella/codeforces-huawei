"""A pending request u -> v depends on the current neighbors of u and v.
Index requests at those endpoints. An accepted change wakes nearby requests."""
from common import *
def events(s):
 s=sub(s,'static int oldP=',r'''struct Event46{
 struct Pair{int u,e;};
 Pair byV[505],byU[505],buf[256];
 unsigned top=0;
 int frac=0,rate=atoi(envs("EVENT","5")),mode=atoi(envs("WHAT","0"));
 unsigned mask=atoi(envs("SPAN","31"));
 void hit(const State&s,int k){
  if(k>0){
   int u=s.p[k-1];
   if(mode==1)buf[++top&255]={u,-1};
   else if(mode!=2&&byU[u].e)buf[++top&255]=byU[u];
  }
  if(k<N&&mode!=1&&mode!=3){
   int v=s.p[k];
   if(byV[v].e)buf[++top&255]=byV[v];
  }
 }
 void act(const State&s,const Move&m){
  hit(s,m.a);hit(s,m.b+m.a>m.c+1?m.b:m.a+m.c+1-m.b);hit(s,m.c+1);
 }
 void choose(uint64_t r,int&u,int&e){
  if(int(r>>24&15)<frac&&top>mask){
   Pair x=buf[(top-((r>>12)&mask))&255];u=x.u;
   e=x.e<0?tableQ[u][r>>35&31]:x.e;
  }else if(e>>16)byU[u]=byV[e&65535]={u,e};
 }
} events46;
static int oldP='''.replace('m.b+m.a>m.c+1?m.b:m.a+m.c+1-m.b','m.a+m.c+1-m.b'))
 s=sub(s,' int v=e&65535;\n if(int((r>>47)',' events46.choose(r,u,e);\n int v=e&65535;\n if(int((r>>47)')
 s=sub(s,' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;', ''' int e=tableQ[u][a>>35&31];
 events46.choose(a,u,e);
 int i=s.pos[u]+1,v=e&65535;''')
 s=sub(s,'    turn(s,w,h,p);return true;','    turn(s,w,h,p);events46.act(s,h);return true;')
 s=sub(s,'   if(!m.type)turn(s,win,m,diff);else','   if(!m.type){turn(s,win,m,diff);events46.act(s,m);}else')
 s=sub(s,'   if(soft&&dual.mode','   events46.frac=frac>=.16?events46.rate:0;\n   if(soft&&dual.mode')
 return s
if __name__=='__main__':write('events',counts(events(base())))
