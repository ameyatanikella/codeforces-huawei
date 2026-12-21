"""Add intermediate feasible prefix sets from speculative rotations to the route graph."""
from common import *
def fragments(s):
 s=sub(s,'static bool chainStep(','''static void log46(const State&,const Move&,int);
static bool chainStep(''')
 s=sub(s,' Move inv;inv.a=m.a;', ''' log46(s,m,depth);
 Move inv;inv.a=m.a;''')
 s=sub(s,' void save(const State&s,double frac){',''' static constexpr int cap46=2048;
 struct Extra{U64 bits,tag;};
 Extra window46[505][cap46];
 int slots46[505]={},credit46=0,time46=0,gen46=0;
 int amount46=atoi(envs("CAPTURE","4")),mode46=atoi(envs("MODE","0"));
 void record(const State&s,const Move&m,int depth){
  if(!credit46||(mode46==1&&depth==prevDepth)||(mode46==2&&depth!=prevDepth))return;
  --credit46;
  U64 a=0,b=0;
  for(int i=0;i<m.a;i++){a^=key[s.p[i]];b^=tag[s.p[i]];}
  for(int i=m.a;i<m.c;i++){
   int u=s.p[i];a^=key[u];b^=tag[u];
   window46[i][slots46[i]++&(cap46-1)]={a,b};
  }
 }
 void save(const State&s,double frac){''')
 s=sub(s,'  next+=(.985-start)/size;', '''  credit46=amount46;
  next+=(.985-start)/size;''')
 s=sub(s,'   int q=0;\n   int ref=s.p[k]', '''   int nr=min(slots46[k],cap46);
   for(int j=0;j<nr&&y->count<M;j++){
    auto h=window46[k][(slots46[k]-1-j)&(cap46-1)];
    y->add(h.bits,h.tag);
   }
   int q=0;
   int ref=s.p[k]''')
 s=sub(s,'static Trellis net;', '''static Trellis net;
static void log46(const State&s,const Move&m,int depth){net.record(s,m,depth);}''')
 return s
if __name__=='__main__':write('fragments',counts(fragments(base())))
