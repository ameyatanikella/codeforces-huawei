from build import *
def joinable(z):
 return replace(z,'struct Filter{',(D/'quorum.inc').read_text()+'\nstruct Filter{')
def probe(z):
 z=joinable(z)
 z=z[:z.index(' toll=.15;slotPrices();')]+r''' PREFN.resize(N);PREF.resize(24*N);
 initQ(6);
 auto read=[&](const char*name){
  FILE *f=fopen(getenv(name),"r");if(!f)abort();
  vector<int>p(N);
  for(int&i:p){if(fscanf(f,"%d",&i)!=1)abort();--i;}
  fclose(f);
  if(!validOrder(p)||fullCost(p)>B)abort();
  return p;
 };
 auto a=read("FIRST"),b=read("SECOND");
 if(scoreF(a)<scoreF(b))swap(a,b);
 int16_t q[505];copy_n(b.data(),N,q);
 State t;t.init(a);
 double x0=100*exp(t.F())/U;
 printf("%.10f %.10f ",x0,100*exp(scoreF(b))/U);
 for(int i=0;i<2;i++){
  State s=t;
  double t0=double(clock())/CLOCKS_PER_SEC;
  jointOrder.count=0;jointOrder.room=0;jointOrder.fail=false;
  bool ok=jointOrder.solve(s,q,!i,230000);
  double tm=double(clock())/CLOCKS_PER_SEC-t0;
  if(!validOrder(s.p)||fullCost(s.p)>B)abort();
  if(jointOrder.count>jointOrder.estimate)abort();
  printf("%d %d %d %d %.8f %.10f ",jointOrder.estimate,jointOrder.count,jointOrder.room,ok,tm,100*exp(s.F())/U-x0);
 }
 printf("\n");
 return 0;
}
'''
 return z
def bench(tag,g,h,stem):
 from panel import cases
 import statistics as st
 paths=[]
 for p in (B/tag).glob('*_'+g+'.out'):
  key=p.name[:-len(g+'.out')]
  q=B/tag/(key+h+'.out');folder,key0=key.strip('_').split('_',1)
  if not q.exists():continue
  file=B/folder/(key0+'.in')
  if not file.exists():continue
  paths.append((file,p,q))
 def run(item):
  file,p,q=item
  with file.open()as f:
   r=sp.run([B/'jointprobe'],stdin=f,env=dict(os.environ,FIRST=str(p),SECOND=str(q)),text=True,capture_output=True,timeout=60)
  if r.returncode or len(r.stdout.split())!=14:raise RuntimeError((p,r.returncode,r.stderr[:95]))
  return [str(file)]+r.stdout.split()
 rows=[]
 with (D/(stem+'.tsv')).open('x')as out,concurrent.futures.ThreadPoolExecutor(3)as pool:
  for z in pool.map(run,sorted(paths)):print(*z,sep='\t',file=out,flush=True);rows.append(list(map(float,z[1:])))
 for i in (2,8):
  ok=sum(t[i+1]>0 for t in rows);win=sum(t[i+3] for t in rows)
  delta=25*st.mean(t[i+5]for t in rows)
  print(stem,'block'if i==2 else 'single',len(rows),'visited',ok,'improved',int(win),'overall delta per 25',round(delta,4),'cpu_ms',round(1000*st.mean(t[i+4]for t in rows),3))
if __name__=='__main__':
 if len(sys.argv)==1:print(len(probe(kagu())))
 elif sys.argv[1]=='build':compile_one('jointprobe',probe(kagu()))
 elif sys.argv[1]=='run':bench(*sys.argv[2:])
