from profile import base
import ripple,penta,local_heat
def receiving(s):
 # Keep only the right endpoint in the rolling register used by mode 1.
 s=ripple.change(s,dict(MODE=1,BACK=24,BEGIN=.38))
 i=s.index('struct Events{');j=s.index('static int oldP=',i)
 s=s[:i]+'''// Track the most recent new joins, including the final accepted
// rotation of a repair. Select their receiving jobs as proposal roots.
struct Events{
 int head[32];
 unsigned count=0;
 bool on=false;
 void mark(const State&s,int i){
  if(i>0&&i<N)head[count++&31]=s.p[i];
 }
 void put(const State&s,const Move&m){
  if(!on)return;
  mark(s,m.a);mark(s,m.c+1);
  if(!m.type)mark(s,m.a+m.c+1-m.b);
 }
 bool step(uint64_t r,int&u)const{
  if(!on||!count||((r>>21)&15)>=5)return false;
  unsigned age=(unsigned((r>>5)&65535)*min(count,24u))>>16;
  u=head[(count-1-age)&31];return true;
 }
} changed;
'''+s[j:]
 i=s.index('bool Events::step(');j=s.index('// Each recursion level',i);s=s[:i]+s[j:]
 s=s.replace('if(1)changed.put(s,h);','changed.put(s,h);')
 return s
def thermal(s,trust=False):
 s=local_heat.modify(s,dict(MODE=4,STRENGTH=-.35,BEGIN=.24) if trust else dict(STRENGTH=-.28))
 i=s.index(' void record(int u,int v,int old')
 j=s.index(' void update(double t)',i)
 s=s[:i]+''' void record(int u,int v,int old){
  seen[u]+=((v!=old)-seen[u])*.24;
 }
'''+s[j:]
 s=s.replace('local.record(u,v,prev[u],!(row&h),min(12,abs(place[u]-k)));','local.record(u,v,prev[u]);')
 if trust:
  s=s.replace('seen[u]+=((v!=old)-seen[u])*.24;', 'seen[u]+=(trust[u]/16.-seen[u])*.24;')
  s=s.replace('void record(int u,int v,int old)','void record(int u)').replace('local.record(u,v,prev[u]);','local.record(u);')
 i=s.index('  int mode=0;\n  if(mode==1)return x;');j=s.index('  return (x+y+z)',i)
 s=s[:i]+s[j:]
 return s
def alter(plan):
 s=base()
 if plan in ('receiver','twin','quintHead','thaw'):s=receiving(s)
 if plan in ('thermal','twin'):s=thermal(s)
 if plan in ('loosen','thaw'):s=thermal(s,True)
 if plan in ('quint','quintLite','quintHead'):
  p=dict(DEP=3,EXTRA=3,SPAN=36,BIAS=14,EVERY=1023)
  if plan!='quint':p.update(SPAN=42,EVERY=2047,BEGIN=.35)
  s=penta.change(s,p)
 return s
