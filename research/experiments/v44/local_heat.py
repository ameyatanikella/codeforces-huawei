"""Local, path-dependent temperature using per-job turnover or endpoint mobility."""
from profile import b,base
from branch import counts
def modify(s,cfg=None):
 def sub(a,v):
  nonlocal s
  assert s.count(a)==1,a
  s=s.replace(a,v)
 opts=dict(STRENGTH=.34,RATE=.24,MODE=0,BEGIN=.16,END=.967,LIMIT=1.7,BLEND=0)
 fields='' if cfg is not None else ''.join('static const '+('int 'if type(y)is int else 'double ')+'T'+x+'='+('atoi'if type(y)is int else 'atof')+'(envs("T_'+x+'","'+str(y)+'"));\n'for x,y in opts.items())
 def v(k):return 'T'+k if cfg is None else str(cfg.get(k,opts[k]))
 sub('struct Flow{',fields+'''struct LocalBath{
 double seen[505]={},warmth[505];
 bool live=false;
 void record(int u,int v,int old,int add,int dist){
  double x=v!=old;
  int type='''+v('MODE')+''';
  if(type==1)x=dist*.0833333;
  if(type==2)x=.52*(v!=old)+.48*add;
  if(type==3)x=.5*(v!=old)+.5*dist*.0833333;
  if(type==4)x=trust[u]/16.;
  seen[u]+=(x-seen[u])*'''+v('RATE')+''';
 }
 void update(double t){
  live=t>='''+v('BEGIN')+'''&&t<'''+v('END')+''';
  if(!live)return;
  double mid=0,q=0;
  for(int u=0;u<N;u++)mid+=seen[u],q+=seen[u]*seen[u];
  mid/=N;
  double den=1./sqrt(max(.0064,q/N-mid*mid));
  for(int u=0;u<N;u++){
   double w=clamp((mid-seen[u])*den,-'''+v('LIMIT')+''','''+v('LIMIT')+''');
   warmth[u]=clamp(1.+w*'''+v('STRENGTH')+''',.45,1.95);
  }
 }
 double factor(const State&s,const Move&m)const{
  if(!live||m.type)return 1;
  double x=warmth[s.p[m.b-1]],z=warmth[s.p[m.c]],y=m.a?warmth[s.p[m.a-1]]:1.;
  int mode='''+v('BLEND')+''';
  if(mode==1)return x;
  if(mode==2)return .4+.6*max(x,max(y,z));
  return (x+y+z)*(1./3.);
 }
} local;
struct Flow{''')
 sub('   dif+=v!=prev[u];add+=!(row&h);row|=h;','''   local.record(u,v,prev[u],!(row&h),min(12,abs(place[u]-k)));
   dif+=v!=prev[u];add+=!(row&h);row|=h;''')
 sub('  if(++periods==1)return;', '  local.update(fraction);\n  if(++periods==1)return;')
 sub('   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;', '   double coin=(carry>=0?carry:coins[rng.next()&4095]/invT)*local.factor(s,m);')
 return s
if __name__=='__main__':(b/'bath.cpp').write_text(modify(counts(base())))
