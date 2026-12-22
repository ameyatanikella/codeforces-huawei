# add counters to a fixed build: how often each hot path runs
from pathlib import Path
s=Path('o4_fx.cpp').read_text()
s=s.replace('struct RNG{','static long CN[16];\nstruct RNG{',1)
def R(a,b):
    global s
    assert s.count(a)==1,(s.count(a),a);s=s.replace(a,b)
R(' if(depth==prevDepth)retried=false,extraSteps=8;',' CN[0]++;if(depth==prevDepth)retried=false,extraSteps=8,CN[1]++;')
R('return false;\n\n int old=w.before(m);\n oldKey','{CN[2]++;return false;}\n\n int old=w.before(m);\n oldKey')
R(' for(int t=ns;t&7;t++)',' CN[3]+=ns;for(int t=ns;t&7;t++)')
R('   const int q=t+__builtin_ctz(f),i=ci[q]','   CN[4]++;const int q=t+__builtin_ctz(f),i=ci[q]')
R('static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){','static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){CN[5]++;CN[6]+=m.c+1-m.a;CN[7]+=min(m.b-m.a,m.c+1-m.b)<=4;')
R('static inline bool fan(const State&s,RNG&r,Move&m,double invT,double price,double slack,double&carry){','static inline bool fan(const State&s,RNG&r,Move&m,double invT,double price,double slack,double&carry){CN[8]++;')
R('  extension=recovery/invT;\n','  CN[9]++;extension=recovery/invT;\n')
R('  double d=deltaF(s,m,1,price);\n  if(soft){','  CN[10]++;double d=deltaF(s,m,1,price);\n  if(soft){')
R(' unsigned hs=0;',' for(int i=0;i<11;i++)printf("%ld ",CN[i]);puts("");unsigned hs=0;')
Path('o4_st.cpp').write_text(s)
