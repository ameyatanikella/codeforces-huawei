from closure import *
from cpu import cpu
from panel import cases
import statistics as st
def trace(z):
 z=replace(z,'struct Collector{', '''struct Counts{
 int calls=0,off=0,ways=0,legal=0,slides=0,done=0,eligible=0;
 double saving=0.,value=0.,climb=0.,duration=0.,versus=0.;
} cc[5];
struct Collector{''')
 z=replace(z,'  int src=size,sink=src+1;', '  auto&r0=cc[min(4,(int)(part*5))];r0.calls++;\n  int src=size,sink=src+1;')
 z=replace(z,' int mode=0,size=0,cap=0,stride=0;', ' int mode=0,size=0,cap=0,stride=0;double part=0;')
 z=replace(z,'  if(count==size||!count||cost>B)return false;', '  if(count==size||!count||cost>B)return false;\n  r0.ways++;r0.off+=size-count;')
 z=replace(z,'  bool move=improve>', '''  if(!penalty)r0.legal++;
  if(improve>0){r0.eligible++;r0.saving+=improve/scal;}
  if(improve>0&&!penalty){
   r0.value+=improve/scal;r0.slides++;
   if(exact>BEST_F){
    r0.climb+=(exact-BEST_F)/scal;r0.done++;
   }
  }
  bool move=improve>''')
 z=replace(z,'  bool took=settle(s,w,price,pressure,T);','''  auto&counts=cc[min(4,(int)(frac*5))];
  part=frac;
  auto a=chrono::steady_clock::now();
  bool took=settle(s,w,price,pressure,T);
  counts.duration+=chrono::duration<double>(chrono::steady_clock::now()-a).count();''')
 z=replace(z,'purse.reset();closeWindows();',r'''purse.reset();closeWindows();
 for(const auto&x:cc)fprintf(stderr,"%d %d %d %d %d %d %d %.5f %.5f %.5f %.6f\n",x.calls,x.ways,x.off,x.legal,x.eligible,x.slides,x.done,x.saving,x.value,x.climb,x.duration);''')
 return cpu(z)
def gather(tag):
 group='traits36411:1:0:4,tough70891:2:0:6,dag4147:0:0:6,wide38681:0:0:4'
 def job(item):
  p,m=item
  with p.open()as f:q=sp.run([B/'cstudy'],env=dict(os.environ,ROUTE_TL='1.9',TRIAL=str(m)),stdin=f,capture_output=True,text=True,check=True,timeout=60)
  return p,m,[list(map(float,row.split()))for row in q.stderr.splitlines()]
 with (D/(tag+'.tsv')).open('x')as out,concurrent.futures.ThreadPoolExecutor(5)as p:
  for title,m,S in p.map(job,((p,m)for p in cases(group)for m in (136,137,138))):
   for i,row in enumerate(S):print(title,m,i,*row,sep='\t',file=out,flush=True)
def report(tag):
 rows=[s.split()for s in(D/(tag+'.tsv')).read_text().splitlines()]
 print('mode  bucket  cuts subsets omitted  legal profitable  useful  offers  gain costed gainLegal toBest time')
 for q in [136,137,138]:
  for i in [1,2,3,4,5]:
   n=[list(map(float,row[3:]))for row in rows if int(row[1])==q and (i==5 or int(row[2])==i)]
   if n:print(q,i,*(round(st.mean(v)*(5 if i==5 else 1),3)for v in zip(*n)))
if __name__=='__main__':
 if len(sys.argv)==1:print(len(trace(closure(kagu()))))
 elif sys.argv[1]=='build':compile_one('cstudy',trace(closure(kagu())))
 elif sys.argv[1]=='test':gather('ctstats');report('ctstats')
 else:report('ctstats')
