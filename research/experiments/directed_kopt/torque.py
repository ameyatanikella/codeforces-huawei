"""Score move-wide position changes from diffused link preferences in O(1)."""
from matched import compare as show_paired
import likelihood
from marchrelease import deepMove
from extensions import *
from balanced_clock import test
n='lktorque'
def build(plan=None,parent=None):
 z=likelihood.build(1,parent or deepMove(32))
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('struct State{\n vector<int>p,pos;', 'static int aim[505]={};\nstruct State{\n vector<int>p,pos,projection;')
 sub('  PP.assign(N+1,0);','  PP.assign(N+1,0);projection.assign(N+1,0);')
 sub('   pos[p[k]]=k;', '   pos[p[k]]=k;projection[k+1]=projection[k]+aim[p[k]];')
 sub('  s.PP[k+1]=r+=z.p;', '  s.PP[k+1]=r+=z.p;s.projection[k+1]=s.projection[k]+aim[v];')
 sub('struct Likelihood{',source('attraction').replace(' int aim[505]={};','')+'struct Likelihood{')
 sub('   chance[i][j]=p;\n  }\n','   chance[i][j]=p;\n  }\n  attraction.prepare(b,chance);\n')
 sub('static inline double deltaF(','''static inline double pull(const State&s,const Move&m){
  if(!attraction.force)return 0.;
  int a=m.a,b=m.b,c=m.c+1,d=m.j;
  auto sum=[&](int i,int j)->ll{return s.projection[j]-s.projection[i];};
  ll delta;
  if(m.type==2)delta=(c-b)*sum(a,b)+(a-d)*sum(d,c)+(c-d-(b-a))*sum(b,d);
  else if(m.type)delta=(c-1-a)*(aim[s.p[a]]-aim[s.p[c-1]]);
  else delta=(c-b)*sum(a,b)-(b-a)*sum(b,c);
  ++attraction.tested;attraction.size+=abs(delta*attraction.force);
  if((attraction.mode&65536)&&attraction.tested%1709==0){
   ++attraction.checked;
   State q=s;
   applyMove(q,m);
   ll pay=0;
   for(int i=0;i<N;i++){
    pay+=i*(aim[q.p[i]]-aim[s.p[i]]);
    if(q.projection[i+1]!=q.projection[i]+aim[q.p[i]]||s.projection[i+1]!=s.projection[i]+aim[s.p[i]])abort();
   }
   if(pay!=delta)abort();
  }
  return delta*attraction.force;
 }
static inline double deltaF(''')
 sub('double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;', '''double steer=pull(s,h);
   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B+steer;''')
 sub('double val=room+deltaF(s,h,1,price)+bonus;', 'double val=room+deltaF(s,h,1,price)+bonus+steer;')
 sub('    adjustAt=frac+.052;', '    adjustAt=frac+.052;attraction.price(frac,scal);')
 sub('relief.update(s,frac);likely.bias(frac,scal,relief.rebate);','relief.update(s,frac);if(!(attraction.mode&32768))likely.bias(frac,scal,relief.rebate);')
 sub('   d+=relief.add(s,m);','   d+=relief.add(s,m)+pull(s,m);')
 if plan is None:
  sub(' likely.init();',' attraction.mode=atoi(envs("STUDY","0"));likely.init();')
  sub('purse.reset();closeWindows();',r'''fprintf(stderr,"torque %ld %ld %ld %.8f %ld\n",iters,accepted,attraction.tested,attraction.size,attraction.checked);
 purse.reset();closeWindows();''')
 else:
  sub(' int mode=0;\n\n double force=0;',f' static constexpr int mode={plan};\n double force=0;')
  sub(' long tested=0,checked=0;\n double size=0;')
  z=cut(z,'  ++attraction.tested;', '  return delta*attraction.force;')
  assert all(t not in z for t in ('abort();','STUDY','fprintf(stderr'))
 return z
def stats(tag):
 checks=0
 for q in sorted(next(iter(read([tag]).values()))):
  if not q.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+q+'.log')]
  v=list(map(st.mean,zip(*rows)))
  checks+=sum(a[-1]for a in rows)
  print(q,'steps %.3f M accepted %.3fk tested %.3f M size %.4g'%(v[0]*1.e-6,v[1]*1.e-3,v[2]*1.e-6,v[3]/max(1,v[2])))
 print('checks',int(checks))
def proof():
 tag='lktorqueproof';write(n,build());cc(n)
 trial(tag,'balance39',1,[n+':'+str(x+65536)for x in [1,2,4,8,16,32,64,128,256,1024,2048,4096,8192,16384,32768]],.73,547832,include={1,2,3,5,6,7,10,11,13,14,16,18,20,21,22,23,25})
 stats(tag)
def pilot():
 assert len(read(['lktorqueproof']))==17
 tag='lktorque_a'
 modes=[0,1,2,4,8,16,32,64,128,256,512,513,1024,1025,1040,2048,4096,8192,8193,16384,32768,32769,32770,33792]
 test(tag,'balance39',0,[n+':'+str(i)for i in modes]+['judge403035776']+['pathlk'+str(v)for v in [26,36,47,49,51,52,53,54,55,56,57,58,59]if(g/('pathlk'+str(v))).exists()],3.6,721911)
 stats(tag);report([tag])
if __name__=='__main__':
 from sixpace import use_recent
 use_recent()
 if not (f/'lktorqueproof.csv').exists():proof()
 pilot()
