"""For an exchange of two same-size blocks the middle section does
not move. Price only the two ends. In the singleton case share the
existing swap implementation, including the rollback."""
from workshop import *
import yoke
from isowork import isolate
from forecast_next import panels
from duels import read,report
import statistics as st
def make(z,m,fast=True):
 assert m in [3,129]
 z=yoke.make(z,m)
 def sub(a,t,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a));z=z.replace(a,t)
 def chunk(a,t,q):
  nonlocal z
  assert z.count(a)==1,a
  i=z.index(a);j=z.index(t,i)
  z=z[:i]+q+z[j:]
 sub('struct Yoke{static constexpr int mode='+str(m)+';}yoke;','')
 chunk('  if((yoke.mode&1)','   int used[12]',('  if(!more.b){\n'if m==3 else '  {\n')+'   constexpr int hmax=2;\n')
 chunk('    double prime=room+slope*','    float *fa=', '')
 chunk('     int l=1,r=1;','     int b=f?x:', '     constexpr int l=1,r=1;\n' if m==3 else '     int l=1+((tick+x+y+f)%3),r=l;\n')
 sub('if(relief.strength&&!(yoke.mode&256))','if(relief.strength)')
 sub('if(!depth||(yoke.mode&4096))continue;','if(!depth)continue;')
 chunk('   if(archive){\n    int t=chronicle.slot','    for(int j=0;j<hmax;j++){','   {\n')
 assert 'yoke.mode'not in z
 if not fast:return z
 if m==3:
  sub('     Move h;h.type=2;h.a=a;h.b=b;h.c=d-1;h.j=c;', '     Move h;h.type=1;h.a=a;h.b=b;h.c=d-1;h.j=c;')
  sub('inv.type=2;inv.j=cuts[3]','inv.type=1;inv.j=cuts[3]')
  i=z.index('   constexpr int hmax=2;')
  z=z[:i]+z[i:].replace('fourPrec(s,h)','precedenceSwap(s,h)')
 else:
  needle='   int j=m.j,d=c+1,z=-old;'
  sub(needle,needle+'''
   if(b-a==d-j){
    z=0;
    for(int k=0;k<b-a;k++){
     int u=a+k,v=j+k;
     int x=distance(s.p[u],v),y=distance(s.p[v],u);
     if(max(x,y)>8)return forbidden;
     z+=x*weight[u]+y*weight[v]-D[u]-D[v];
    }
    return z;
   }''')
  # There is no early acceptance in the original delta routine.
  # The final rejection always uses the full change in penalty.
  sub('  if(m.type==1){\n   refresh(s,a);', '''  if(m.type==2&&m.b-a==c+1-m.j){
   for(int k=0;k<m.b-a;k++)refresh(s,a+k),refresh(s,m.j+k);
  }
  else if(m.type==1){
   refresh(s,a);''')
  a=' int temp[505];auto p=s.p.data();'
  sub(a,a+'''
 if(b-a==d-c){
  ll po=(s.PO[d]-s.PO[c])-(s.PO[b]-s.PO[a]);
  ll pp=(s.PP[d]-s.PP[c])-(s.PP[b]-s.PP[a]);
  swap_ranges(p+a,p+b,p+c);
  s.rebuild(a,b-1);
  for(int k=b+1;k<=c;k++)s.PO[k]+=po,s.PP[k]+=pp;
  s.rebuild(c,d-1);return;
 }''')
 assert z.count('{')==z.count('}')
 return z
keys=['swfast3','swfast129']
def build():
 for n,m in zip(keys,(3,129)):
  save(n,safe(make(dunlin(),m)))
  for k in [True,False]:
   z=make(isolate('dunlin'),m,k)
   save('equal_'+(n if k else 'old'+n),z)
 jobs=keys+['equal_'+p+n for n in keys for p in ('','old')]
 sp.run(['bash',d/'compile.sh',*jobs],check=True)
def bench():
 for f,folder,seed in panels:
  os.environ['EQUAL_PLAN']='equal'+f
  tag='swtest'+f
  trial(tag,folder,2,['equal_'+p+n for n in keys for p in ('','old')]+['equal_dunlin','equal_kagu'],1.89,seed)
  check(tag)
 del os.environ['EQUAL_PLAN']
def check(tag):
 expected={p:int(x)for p,x in (q.split()for q in (b/('equal'+tag[-1]+'.plan')).read_text().splitlines())}
 panel=read([tag])
 assert len(panel)==25
 for n,mode in zip(keys,[3,129]):
  a='equal_'+n;h='equal_old'+n;prev='equal_yoke'+str(mode)+'ab'
  count=orig=0;ratios=[]
  for (t,k),row in panel.items():
   def found(name,group=tag):
    path=b/group/(k+'_'+name+'.out')
    levels=next(z for z in path.with_suffix('.log').read_text().splitlines()if z.startswith('observe ')).split()
    assert int(levels[3])==expected[k]
    return path.read_bytes(),levels[4],levels[5]
   new=found(a)
   count+=new==found(h)
   orig+=new==found(prev,'stepHold'+tag[-1])
   ratios.append(float(row[h]['time'])/float(row[a]['time']))
  print(tag,n,count,'of 25 match simplified original,',orig,'of 25 match prior compiled, median time ratio',round(st.median(ratios),4),flush=True)
  assert count==orig==25
if __name__=='__main__':
 if sys.argv[1]=='build':build()
 elif sys.argv[1]=='test':bench()
 elif sys.argv[1]=='check':
  for flag in ('L','M'):check('swtest'+flag)
 else:
  for n,m in zip(keys,[3,129]):
   for o in (True,False):print(n,o,len(make(dunlin(),m,o)),len(make(isolate('dunlin'),m,o)))
