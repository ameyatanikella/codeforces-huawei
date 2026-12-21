"""Isolate just the last search slice from identical legal routes.
Local instrumentation only. Alternate order with private RNG. Keep other
routines out of the measurement, reset the stored winner after every case."""
from skylift import *
from release_pairs import st,csv,defaultdict
def generate():
 z=blend(gallinule())
 a=z.index('    auto&h=skylift;')
 b0=z.index('    if(net.n&&BEST_F>preBF',a)
 z=z[:a]+r'''    auto&h=skylift;
    const int n=10;
    int opt[n]={0,0,512,513,514,516,518,520,576,640};
    int order[n];iota(order,order+n,0);RNG rand0(rng.s^0x93912defULL);
    for(int j=n;j>1;j--)swap(order[j-1],order[rand0.range(j)]);
    State before=BEST;double old=BEST_F;
    if(!validOrder(before.p)||fullCost(before.p)>B)abort();
    for(int j:order){
     BEST=before;BEST_F=old;cur=before;
     h.mode=opt[j];h.it=h.win=0;h.gain=0.;w.costPrice=1.;
     RNG rr(rng.s^(j==1?0x630ddda15ULL:0ULL));
     double now=elapsed(),end=now+TL*.073;
     if(h.mode)h.apply(cur,rr,end);else w.apply(cur,rr,end);
     double dt=elapsed()-now;
     if(BEST_F<old||!validOrder(BEST.p)||fullCost(BEST.p)>B||fabs(BEST_F-scoreF(BEST.p))>1.e-9)abort();
     fprintf(stderr,"matched %d %d %.10f %.10f %.7f %d %d\n",j,h.mode,100*exp(old)/U,100*exp(BEST_F)/U,dt,h.it,h.win);
    }
    cur=before;BEST=before;BEST_F=old;
''' + z[b0:]
 save('skyliftMatch',z)
def measure(tags):
 cells={};modes={}
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   assert float(r['points'])>0
   c=r['case']
   if r['name']!='skyliftMatch' or int(c.split('_N')[-1])<50:continue
   q={};starts=set()
   for l in (b/t/(c+'_skyliftMatch.log')).read_text().splitlines():
    if not l.startswith('matched '):continue
    _,j,k,lo,hi,dt,calls,won=l.split()
    starts.add(lo);modes[int(j)]=int(k)
    q[int(j)]=[25*(float(hi)-float(lo)),float(dt),int(calls),int(won)]
   assert len(starts)==1 and len(q)==10
   cells[t,c]=q
 print(len(cells),'independent starts, 2 reference beams each')
 print('id mode gain vsBeam SE W/L improved calls time')
 for j,k in sorted(modes.items()):
  a,t,it,w=map(list,zip(*(q[j]for q in cells.values())))
  x=[q[j][0]-.5*(q[0][0]+q[1][0])for q in cells.values()]
  print('%d %3d %.5f %+.5f %.5f %d/%d %d %.1f %.4f'%(j,k,st.mean(a),st.mean(x),st.stdev(x)/len(x)**.5,sum(u>1e-7 for u in x),sum(u< -1.e-7 for u in x),sum(u>1.e-7 for u in a),st.mean(it),st.mean(t)))
if __name__=='__main__':
 if sys.argv[1:]:measure(sys.argv[1:])
 else:generate()
