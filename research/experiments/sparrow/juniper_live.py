"""Select the second attempt only upon returning to the relevant level.
Prioritize branches using the actual table state after the first failure.
The primary traversal and its first two priorities are left unchanged.
No change to the true bill, penalty, acceptance threshold or answer."""
from loon import *
def coeffs(test=False):
 if test:
  return [[.005 if j in [0,4,8,13,16,28,36] else 0. for j in range(38)]for k in range(12)]
 beta={}
 for line in (d/'juniper.dat').read_text().splitlines():
  if not line.startswith('fit '):continue
  _,group,model,*data=line.split()
  row=[0.]*38
  for item in data:
   tag,n=item.split('=')
   row[int(tag)]=float(n)
  beta[int(group),int(model)]=row
 assert len(beta)==24
 return [[(a+b)*.5 for a,b in zip(beta[0,i],beta[1,i])]for i in range(12)]
def use_retry(z,test=False,fixed=None,degree='.8',gate='true',avoid=False):
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,b)
 dyn=fixed is None
 w=coeffs(test)
 def active(k):return dyn or w[fixed][k]!=0
 features={
  0:'double(overlap)',4:'q',5:'bad',6:'mid',7:'strong',8:'double(shared)',
  9:'weak(i,a)+weak(j,b)+weak(k,c)+low/scal',10:'clamp(q+.82*bad,-.38,.38)',11:'clamp(bad-.72,-.32,.32)',
  12:'double(tick-dead[a][k]<timeoutR)',13:'double(hit)',14:'clamp(pressure*h.j/scal,-1.,1.)',15:'clamp(h.dC*price*INV_B/scal,-1.,1.)',
  16:'double(e.saved)',17:'double(min(m-l,r-m)==1)',18:'min(1.,min(m-l,r-m)*.1)',19:'double(r-l)/N',
  26:'double(w.total+h.j==0)',27:'double(g==m)',28:'clamp(raw+bad,-.18,.18)',29:'clamp(raw+bad+mid,-.55,.55)',
  30:'clamp(e.bonus/scal,-.7,.7)',31:'double(tail==s.p[g-1]||head==s.p[g])',32:'double(i==N||c==N)',
  33:'double(mid>.51)',34:'clamp(raw,-.16,0.)',35:'double(tail<N&&head<N&&weight[tail][head]<-1.e6)',
  36:'e.priority/scal',37:'double((tail==oldTail)+(head==oldHead))'}
 assert dyn or not set(i for i,x in enumerate(w[fixed])if x)-set(features)
 def fmt(k):
  return 'coef['+str(k)+']' if dyn else '('+format(w[fixed][k],'.7g')+')'
 expr='+'.join(fmt(k)+'*('+v+')'for k,v in features.items()if active(k))
 decl='''// Remember eligible children at this depth. They have no effect
// beyond its single retry. The order is restored before using a child.
struct Juniper{
 struct Item{Move m;double room,priority,bonus;bool saved;};
 Item rows[24][104];
 int len[24];
'''
 if dyn:
  lines=['{'+','.join(format(a,'.7g') for a in r)+'}' for r in w]
  decl+=''' static constexpr double weights[12][38]={'''+','.join(lines)+'''};
 int mask=0,model=0;
 double blend=0,phase=0;
 long long roots=0,tries=0,used=0,choices=0,steps=0,wins=0,total=0,hits=0,checked=0;
 void init(){
  mask=atoi(envs("MODE","0"));model=(mask&15)-1;
  blend=mask&16?.38:mask&32?.72:1.;
  if(mask&64)blend=0.;
  if(mask&128)blend*=-1.;
 }
 bool open(int d){
  if(model<0||model>11||retried||!d)return false;
  if(mask&256&&d==prevDepth)return false;
  if(mask&512&&d!=prevDepth)return false;
  if(mask&1024&&phase<.57)return false;
  if(mask&2048&&phase>=.57)return false;
  if(mask&4096&&d<prevDepth-2)return false;
  return true;
 }
 void show(long it,long ac){
  fprintf(stderr,"juniperLive %d %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld %lld\\n",mask,it,ac,roots,tries,used,choices,steps,wins,total,hits,checked);
 }
'''
 decl+=''' void add(int d,Move h,double val,double gain,int p,double bonus,bool saved){
  int&n=len[d];
  if(n>=104)abort();
  h.j=p;
  rows[d][n++]={h,val,gain,bonus,saved};
 }
 static bool same(const Move&x,const Move&y){return x.a==y.a&&x.b==y.b&&x.c==y.c;}
 void choose(const State&s,const WindowPenalty&w,const Move&main0,int d,int g,double low,double price,double pressure,Move&backup,double&credit){
  int n=len[d];
  if(same(backup,main0))return;
'''
 if dyn:
  decl+='''  ++tries;
  if(n<3)return;
  const double *coef=weights[model];
  Move prev=backup;
  double oldCredit=credit;
'''
 else:decl+='  if(n<3)return;\n'
 decl+='''  auto weak=[&](int u,int v){
   if(u==N||v==N)return 0.;
   unsigned q=junction[u][v];
   return (res[u]+bid[v]-(q&524287)*s.invQG*.001+(q>>19)*.000002)/scal;
  };
'''
 if active(37):
  decl+='''  int oldTail=-1,oldHead=-1;
  double peak=-1.e30;
  int cut[3]={main0.a,main0.b,main0.c+1};
  for(int u=0;u<3;u++){
   int i=cut[u]?s.p[cut[u]-1]:N,k=cut[(u+1)%3],j=k<N?s.p[k]:N;
   double p=weak(i,j);if(p>peak)peak=p,oldTail=i,oldHead=j;
  }
'''
 if (active(0)or active(8))and not active(37):decl+='  int cut[3]={main0.a,main0.b,main0.c+1};\n'
 decl+='''  int best=-1;
  double high=-1.e25;
  for(int u=0;u<n;u++){
   auto&e=rows[d][u];auto&h=e.m;
   if(same(h,main0))continue;
   int l=h.a,m=h.b,r=h.c+1;
   int i=l?s.p[l-1]:N,j=s.p[m-1],k=s.p[r-1],a=s.p[l],b=s.p[m],c=r==N?N:s.p[r];
   double x=weak(i,b),y=weak(j,c),z=weak(k,a);
   double bad=max({x,y,z}),strong=min({x,y,z}),mid=x+y+z-bad-strong;
   int tail=x==bad?i:y==bad?j:k,head=x==bad?b:y==bad?c:a;
   double raw=(e.room-pressure*h.j)/scal,q=clamp(raw,-2.,0.);
   unsigned id=memo.mark(s,h);auto&cell=memo.saved[id>>16];
   bool hit=cell.when&&cell.key==id&&tide.at-cell.when<4800&&e.room<=cell.room+.024*scal;
'''
 if dyn:decl+='   ++choices;hits+=hit;if(hit&&(mask&8192))continue;\n'
 elif avoid:decl+='   if(hit)continue;\n'
 if active(0)or active(8):
  decl+='''   int now[3]={l,m,r},shared=0,overlap=0;
   for(int a0=0;a0<3;a0++)for(int b0=0;b0<3;b0++)if(now[a0]==cut[b0]){
    ++shared;overlap+=now[(a0+1)%3]==cut[(b0+1)%3];
   }
'''
 decl+='''   double score='''+expr+''';
   double old=e.priority/scal;
   double rank=old+'''+('blend'if dyn else degree)+'''*(score-old);
'''
 if dyn:
  decl+='''   if(mask&16384){
    auto nothing=[](int){return false;};
    if(w.delta(s,h,w.before(h),nothing)!=h.j)abort();
    Move copy=h;deltaBlock(s,copy);
    if(h.dC!=copy.dC||h.dGi!=copy.dGi||h.dEi!=copy.dEi||!isfinite(score))abort();
    ++checked;
   }
   if(mask&32768)rank=old-.077*overlap-.023*(shared-1)-.22*hit;
   if(mask&65536)rank=old-.303*hit;
'''
 decl+='''   if(rank>high&&precedenceBlock(s,h))best=u,high=rank;
  }
  if(best<0)return;
  auto&v=rows[d][best];
'''
 if dyn:
  decl+='''  used++;steps+=!same(prev,v.m);
  if((mask&64)&&!(mask&(32768|65536|8192))){
   if(!same(prev,v.m)||abs(oldCredit-v.room)>1.e-8)abort();
   return;
  }
'''
 decl+='''  backup=v.m;credit=v.room;
 }
} juniper;
'''
 sub('static bool retried;', 'static bool retried;\n'+decl)
 sub(' if(depth==prevDepth)retried=false;', ' if(depth==prevDepth)retried=false;\n const bool choosing='+('juniper.open(depth)' if dyn else 'depth&&!retried&&('+gate+')')+';\n if(choosing)juniper.len[depth]=0;')
 sub('    if(gain<=(branch?second:best))continue;', '    if(gain<=(choosing?-extension:(branch?second:best)))continue;')
 sub('    if(gain<=(branch?second:best)||!precedenceBlock(s,h))continue;', '''    if(choosing&&gain>-extension)juniper.add(depth,h,val,gain,p,bonus,t<0);
    if(gain<=(branch?second:best)||!precedenceBlock(s,h))continue;''')
 sub('    retried=true;', '    retried=true;\n    if(choosing)juniper.choose(s,w,more,depth,g,low,price,pressure,backup,credit);')
 if dyn:
  sub(' const double curve=0.11,',' juniper.init();\n const double curve=0.11,')
  sub('fraction=frac;', 'fraction=frac;juniper.phase=frac;')
  sub(' if(depth==prevDepth)retried=false;', ' if(depth==prevDepth)retried=false,++juniper.roots;')
  sub('    retried=true;', '    retried=true;++juniper.total;')
  sub('if(chainStep(s,w,backup,credit,price,pressure,depth-1)){reply.write(way);return true;}','if(chainStep(s,w,backup,credit,price,pressure,depth-1)){++juniper.wins;reply.write(way);return true;}')
  sub('purse.reset();closeWindows();','juniper.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 test='test'in sys.argv
 z=use_retry(dunlin(),test)
 assert z.count('{')==z.count('}')
 if test:
  print(len(z),len(use_retry(dunlin(),True,10)))
 else:(b/'juniper_live.cpp').write_text(z)
