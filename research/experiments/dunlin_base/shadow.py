"""Sample the two best rejected continuations and measure their next walks on copies.
Do not alter the real path, in particular the failure and success tables and chronicle pointer.
Stored labels use the same initial coin, route, tolerance for soft windows and search depth.
"""
from lab import *
from diagnose import replay
cols='rank paid val dearth second third weak_old other_old credit delta bill dbill risk benefit window taken costWide distance block tiny err central trusted origin short changed recent past late'.split()
targets='ok gain effort genuine'.split()
fields='frac heat depth room'.split()
def row():
 return """
   auto features=[&](const Move&h,double val,double rank){
    int a=h.a,b=h.b,c=h.c+1;
    int x=a?s.p[a-1]:N,y=s.p[b-1],z=s.p[c-1],X=s.p[a],Y=s.p[b],Z=c<N?s.p[c]:N;
    auto loss=[&](int u,int v){
     if(u==N||v==N)return 0.;
     unsigned e=junction[u][v];
     return (res[u]+bid[v]-(e&524287)*.001*s.invQG+(e>>19)*.000002)/scal;
    };
    double l=loss(x,Y),r=loss(y,Z),mid=loss(z,X),hi=max({l,r,mid}),lo=min({l,r,mid});
    double l0=loss(x,X),r0=loss(y,Y),mid0=loss(z,Z),bad=max({l0,r0,mid0});
    double bonus=relief.add(s,h)/scal;
    int d=w.before(h);
    int wt=w.delta(s,h,d,[](int){return false;});
    if(wt==WindowPenalty::forbidden)abort();
    double paid=(val-wt*pressure)/scal;
    double bill=h.dC*price*INV_B/scal;
    double fee=wt*pressure/scal;
    unsigned target=memo.mark(s,h);const auto &trace=memo.saved[target>>16];
    bool hit=trace.when&&trace.key==target&&tide.at-trace.when<4800&&val<=trace.room+.024*scal;
    double e=(x<N?trust[x]:0)+trust[y]+trust[z];
    int q=(l==hi?x:r==hi?y:z),j=(l==hi?Y:r==hi?Z:X);
    double n=0;
    if(q!=N&&j!=N){
     for(int t=0;t<recent.count;t++)n+=recent.next[q][t]==j;
    }
    double capped=min(pruneR,hi*weightR);
    double obs[]={
     rank/scal,paid,val/scal,hi,l+r+mid-hi-lo,lo,bad,l0+r0+mid0-bad,capped,bonus,
     bill,abs(bill),h.dEi*.000002/scal,h.dGi*.001*s.invQG/scal,fee,wt/12.,
     (c-a)*1./N,min(3.,(c-a)/25.),min(10,min(b-a,c-b))/5.,double(min(b-a,c-b)==1),max(0.,hi-pruneR),
     double(hi==mid),e/16.,double(depth==prevDepth),double(a==0||c==N),
     double(tick-dead[X][z]<timeoutR),n/16.,double(hit),max(0.,paid+.2)
    };
    static_assert(sizeof(obs)/sizeof(double)==DIM);
    for(double f:obs)*record++=float(f);
   };
""".replace('DIM',str(len(cols)))
def shadow(z):
 def sub(a,b,count=1):
  nonlocal z
  assert z.count(a)==count,(a,z.count(a))
  z=z.replace(a,b)
 sub('struct Reply{','''static bool shadowing=false;
static double shadowGain,shadowFrac;
static int shadowWork;
struct Reply{''')
 sub(' void write(Trial u){',' void write(Trial u){if(shadowing)return;')
 sub(' if(depth==prevDepth)retried=false;',' if(shadowing)++shadowWork;\n if(depth==prevDepth)retried=false;')
 sub('    reply.write(reply.record(s,h,g));','    if(shadowing)shadowGain=gain;\n    reply.write(reply.record(s,h,g));')
 sub('   dead[arg1][arg2]=tick;','   if(!shadowing)dead[arg1][arg2]=tick;')
 sub('turn(s,w,inv,-v);cell=', 'turn(s,w,inv,-v);if(!shadowing)cell=')
 sub('double frac=(t-start)*invDur;fraction=frac;','double frac=(t-start)*invDur;fraction=frac;shadowFrac=frac;')
 n=2*(len(cols)+len(targets))+len(fields)
 a='   Reply::Trial way=reply.record(s,more,g);'
 sub(a,'''   static RNG pick(371077);
   if(backup.b&&!retried&&!shadowing&&!(pick.next()&31)){
    float data[COUNT],*record=data;
    *record++=shadowFrac;*record++=extension/(recovery*scal);*record++=depth;*record++=room/scal;
'''.replace('COUNT',str(n))+row()+'''
    auto follow=[&](const Move&h,double val,double rank){
     features(h,val,rank);
     State cur=s;WindowPenalty w1=w;
     const int at=chronicle.slot;
     shadowWork=0;shadowGain=0;
     shadowing=true;retried=true;
     bool ok=chainStep(cur,w1,h,val,price,pressure,depth-1);
     chronicle.slot=at;
     shadowing=false;retried=false;
     *record++=ok;*record++=shadowGain/scal;*record++=shadowWork;
     *record++=(cur.F()-s.F()-pressure*(w1.total-w.total))/scal;
    };
    follow(more,remain,best);
    follow(backup,credit,second);
    if(record!=data+sizeof(data)/sizeof(float))abort();
    fwrite(data,1,sizeof(data),stderr);
   }
'''+a)
 return z
if __name__=='__main__':
 y=shadow(base())
 new('shadow',y);new('shadowFixed',replay(y));compile_all('shadow','shadowFixed')
 def checkone(r):
  src=r['src'].read_bytes();env=dict(os.environ,ROUTE_TL='3.4')
  def run(n):return sp.run([g/n],env=env,input=src,stdout=sp.PIPE,stderr=sp.PIPE,check=True)
  a=run('fixedA');b=run('shadowFixed')
  assert a.stdout==b.stdout and a.stdout.startswith(b'327936 '),(r['id'],a.stdout[:80],b.stdout[:80])
  return len(b.stderr)//((2*(len(cols)+len(targets))+len(fields))*4)
 with ThreadPoolExecutor(6)as pool:tally=sum(pool.map(checkone,profiles('one')))
 print('Identical routes, RNG and exact score components for 25 deterministic comparisons, samples',tally,flush=True)
 trial('shadowset','two',0,['shadow'],2.35,7721)
 n=4*(2*(len(cols)+len(targets))+len(fields));logs=list((g/'shadowset').glob('*_shadow.log'))
 assert len(logs)==25 and all(x.stat().st_size%n==0 for x in logs)
 print(sum(x.stat().st_size//n for x in logs),'rows')
