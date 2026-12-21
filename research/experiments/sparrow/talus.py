"""Use one deferred loss function in several move types. Individual
release sources contain only their own switches. The experimental version
checks sampled transitions against fully rescoring both permutations."""
from kagu import *
def align(z,fixed=None):
 live=fixed is None
 def has(j):return live or fixed&j
 def sub(a,r,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a));z=z.replace(a,r)
 def gate(a):return f'(tlMode&{a})' if live else 'true'
 def only(a):return a if live else ''
 i=z.index('// A poor transition can')
 j=z.index('} relief;',i)+len('} relief;')
 relief=z[i:j];z=z[:i]+z[j:]
 header='static int tlMode;\n' if live else ''
 if live:
  sub(' propagateWindows();',' propagateWindows();tlMode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"talus %ld %ld",iters,accepted);
 for(int i=0;i<5;i++)fprintf(stderr," %lld %lld %lld",ta.hits[i],ta.used[i],ta.checked[i]);
 fprintf(stderr,"\\n");purse.reset();closeWindows();''')
 if live or fixed!=1:
  relief=relief.replace(' inline double local(',''' inline double edge(int x,int y)const{
  return !strength||x<0||y<0?0.:rebate[x][y];
 }
 double sum(const State&s)const{
  double v=0;
  for(int h=1;h<N;h++)v+=edge(s.p[h-1],s.p[h]);
  return v;
 }
 inline double local(''')
 if has(8):
  relief=relief.replace('  if(!strength||m.type)return 0.;','''  if(!strength)return 0.;
  if(m.type){
   if(!GATE)return 0.;
   auto part=[&](int i,int j){
    int a=s.at(i-1),b=s.at(j-1),x=s.at(i),y=s.at(j);
    return edge(a,y)+edge(b,x)-edge(a,x)-edge(b,y);
   };
   int c=m.type==2?m.j:m.c,b=m.type==2?m.b:m.a+1;
   return part(m.a,c)+part(b,m.c+1);
  }'''.replace('GATE',gate(8)))
 if live:
  relief+='''
struct TalusAudit{
 ll hits[5]{},used[5]{},checked[5]{};
 double prior=0;
 bool before(const State&s,int k,double q){
  ++hits[k];used[k]+=q!=0;
  if(!(tlMode&16384)||!relief.strength||hits[k]%37)return false;
  prior=relief.sum(s);
  return true;
 }
 void after(const State&s,int k,double q,int opt){
  ll gi,ei;fullGEi(s.p,gi,ei);
  if(gi!=s.Gi||ei!=s.Ei||fullCost(s.p)!=s.cost)abort();
  if((tlMode&opt)&&abs(relief.sum(s)-prior-q)>1.e-8)abort();
  ++checked[k];
 }
} ta;'''
 sub('static int maxBlock,extendC;',header+relief+'\nstatic int maxBlock,extendC;')
 if has(8):
  sub('   d+=relief.add(s,m);','   double change0=relief.add(s,m);d+=change0;')
  if live:
   sub('   else{applyMove(s,m);win.update(s,m,diff);}', '''   else{
    int k=m.type-1;bool check=ta.before(s,k,change0);
    applyMove(s,m);win.update(s,m,diff);
    if(check)ta.after(s,k,change0,8);
   }''')
 if has(16):
  sub(' int dg=0,de=0,delta=-w.before(m)', ' double saved0=0.;\n int dg=0,de=0,delta=-w.before(m)')
  sub('  u=x;v=y;\n  if(i==c)break;', '  if('+gate(16)+')saved0+=relief.edge(u,x)-relief.edge(v,y);\n  u=x;v=y;\n  if(i==c)break;')
  sub('if(s.cost+dc>B||dg*.001*s.invQG-de*2e-6-price*dc*INV_B+coin<=pressure*delta)return false;',
      '''if(s.cost+dc>B||dlogqFast(s.G,s.invQG,dg*.001)-de*2e-6-price*dc*INV_B+coin+saved0<=pressure*delta)return false;'''
      if not live else '''if(s.cost+dc>B||((tlMode&16)?dlogqFast(s.G,s.invQG,dg*.001):dg*.001*s.invQG)-de*2e-6-price*dc*INV_B+coin+saved0<=pressure*delta)return false;
 bool check=ta.before(s,2,saved0);''')
  if live:sub(' w.update(s,m,delta);return true;',' w.update(s,m,delta);if(check)ta.after(s,2,saved0,16);return true;')
 if has(4):
  sub('struct Option{ll cost;double key;int cut,gain,risk,diff;};','struct Option{ll cost;double key;int cut,gain,risk,diff;double saved;};')
  sub('q.put({0,0,h,0,0,0});','q.put({0,0,h,0,0,0,0});')
  sub('     q.put({money,g*slope-r*.000002-money*price*INV_B-diff*pressure,c,g,r,diff});','''     double saved=0.;
     if(GATE&&relief.strength){
      int a=s.p[i-1],b=s.p[i];
      saved=(side?relief.edge(p,t)+relief.edge(a,d):relief.edge(p,b)+relief.edge(f,d))
       -relief.edge(p,d)-relief.edge(a,b);
     }
     q.put({money,g*slope-r*.000002-money*price*INV_B-diff*pressure+saved,c,g,r,diff,saved});'''.replace('GATE',gate(4)))
  sub('   double center=g*slope-r*.000002+coin;', '''   double extra=GATE?relief.edge(u,v)-relief.edge(f,t):0.;
   double center=g*slope-r*.000002+coin+extra;'''.replace('GATE',gate(4)))
  sub('     double d=deltaF(s,m,1,price)-pressure*diff;','''     double add=extra+l.saved+z.saved;
     double d=deltaF(s,m,1,price)-pressure*diff+add;''')
  if live:
   sub('struct Pick{Move m;int mid=0,diff=0;double value=0,key=0;};','struct Pick{Move m;int mid=0,diff=0;double value=0,key=0,add=0;};')
   sub('ans={m,h,diff,d,total}', 'ans={m,h,diff,d,total,add}')
   sub('  apply(s,w,a);if(!w.total)offerBest(s);','''  bool check=ta.before(s,3,a.add);
  apply(s,w,a);if(check)ta.after(s,3,a.add,4);if(!w.total)offerBest(s);''')
 if not live and fixed&1:
  z=z[:z.index('// Take a candidate arc and carry both supporting blocks')]+z[z.index('struct Drift{'):]
  z=z[:z.index('   if(soft&&frac>=archStart')]+z[z.index('   if(soft&&dual.mode'):]
 else:
  if has(2):
   sub(' double temp=archHeat/invT;', ''' double constant0=0.;
 if(GATE&&relief.strength)
  constant0=relief.edge(i,f)+relief.edge(t,j)+relief.edge(u,v)-relief.edge(i,x)
             -relief.edge(u,f)-relief.edge(t,v)-relief.edge(y,j);
 double temp=archHeat/invT;'''.replace('GATE',gate(2)))
   sub('  double raw=m.dGi*s.invQG*.001-m.dEi*2.e-6-m.dC*price*INV_B+credit;', '''  double saved=GATE?constant0+relief.edge(k,x)+relief.edge(y,z)-relief.edge(k,z):0.;
  credit+=saved;
  double raw=m.dGi*s.invQG*.001-m.dEi*2.e-6-m.dC*price*INV_B+credit;'''.replace('GATE',gate(2)))
   if live:
    sub('ans={m,h,left+right,diff,diff};','ans={m,h,left+right,diff,diff,saved};')
    sub(' Pivot::apply(s,w,ans);', ''' bool check=ta.before(s,4,ans.add);
 Pivot::apply(s,w,ans);
 if(check)ta.after(s,4,ans.add,2);''')
  if live:
   sub('   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))','   if(soft&&!(tlMode&1)&&frac>=((tlMode&128)?.83:archStart)&&!(iters&(archEvery-1)))')
   sub('j<max(1,256/archEvery);j++','j<((tlMode&256)?1:max(1,256/archEvery));j++')
 if has(32):
  sub('if(BEST_F>f+1e-12&&BEST_F-s.F()+pressure*win.total>(price-1)*(BEST.cost-s.cost)*INV_B)', 'if(BEST_F>f+1e-12&&BEST_F-s.F()+pressure*win.total+('+gate(32)+'?relief.sum(BEST)-relief.sum(s):0.)>(price-1)*(BEST.cost-s.cost)*INV_B)')
 if live:sub('   if(mainPass&&shortlist&&frac>=nextMerge','   if(!(tlMode&512)&&mainPass&&shortlist&&frac>=nextMerge')
 elif fixed&512:z=z[:z.index('   if(mainPass&&shortlist&&frac>=nextMerge')]+z[z.index('   if(N>=20&&(iters&16383)'):]
 assert z.count('{')==z.count('}')and z.count('struct Relief{')==1
 return z
def ibisbill():return align(kagu(),1)
def spoonbill():return align(kagu(),62)
def hawfinch():return align(kagu(),541)
if __name__=='__main__':
 for n in sys.argv[1:]or ['talus']:
  z=align(kagu())if n=='talus'else globals()[n]()
  if n!='talus':assert 'tlMode'not in z and 'TalusAudit'not in z
  print(n,len(z),flush=True)
  if 'inspect'not in os.environ:
   if n=='talus':(b/'talus.cpp').write_text(z)
   else:squeeze(n,z,565,67400)
