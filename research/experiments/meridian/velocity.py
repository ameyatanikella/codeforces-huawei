from fused import *
from calibrate import synth, compact, trim
from panel import cases
import random,statistics as st,math
def custom():
 z=synth('fused',compare(trim(kagu())))
 z=section(z,'struct Dinic{','HX\nstruct State', '')
 z=section(z,' if(N>1)seeds.push_back({\n  "sidney"', ' State cur;', '')
 z=replace(z,'   anneal(cur,rng,TL*cutoff,.7);', '''   chronicle.active=mobility>.26*N*N&&M<2*N;
   compare.control=2;anneal(cur,rng,TL*cutoff,.7);''')
 z=section(z,'   printf("T %.4f it ', '   return 0;',r'''   printf("it %ld score %.6f ok %d\n",iterations,100*exp(BEST_F)/U,int(validOrder(BEST.p)&&fullCost(BEST.p)<=B));
   for(int i=0;i<2;i++)printf("%d %llu %llu %llu %llu\n",i,(unsigned long long)compare.calls[i],(unsigned long long)compare.levels[i],(unsigned long long)compare.wins[i],(unsigned long long)compare.duration[i]);
''')
 return z
def run(name):
 rng=random.Random(94713)
 group='dag4147:2:0:10,tough70891:2:0:8,order30256:0:0:10,thin37282:1:0:8'
 inputs=cases(group)
 jobs=[]
 for p in inputs:
  order=[0,1,2];rng.shuffle(order)
  jobs.append((p,order))
 rng.shuffle(jobs)
 def one(z):
  p,order=z
  data={}
  for a in order:
   with p.open()as fi:q=sp.run([B/'clockrun'],env=dict(os.environ,WORK='524288',ROUTE_TL='28',TRIAL=str(a)),stdin=fi,capture_output=True,text=True,check=True,timeout=15)
   data[a]=(q.stdout,q.stderr.split())
  if any(len(raw)!=14 for out,raw in data.values()):return p,[],0
  same=all(out==data[0][0]and raw[2:5]==data[0][1][2:5] for out,raw in data.values())
  return p,list(map(float,data[2][1])),same
 ok=total=0;xs=[];lv=[]
 with (D/(name+'.tsv')).open('x')as f,concurrent.futures.ThreadPoolExecutor(4)as pool:
  for p,v,same in pool.map(one,jobs):
   if v and v[5]and v[9]:
    x=(v[8]/v[5])/(v[12]/v[9]);l=(v[8]/v[6])/(v[12]/v[10])
    xs.append(x);lv.append(l)
    print(p,same,x,l,*v,sep='\t',file=f,flush=True);total+=1;ok+=int(same)
    if not same:print('different',p,flush=True)
 print('fixed-work trajectory checksum and order',ok,total)
 def summarize(x):
  print(round(st.median(x),5),round(math.exp(st.mean(map(math.log,x))),5),round(st.stdev(x)/len(x)**.5,5))
 summarize(xs);summarize(lv)
 assert ok==total and total>=25
def compileDiag():
 z=custom()
 compact('time_fuse',z,False)
 shutil.copy(B/'time_fuse_min.cpp',B/'time_fuse.txt')
def samples():
 for m in (1,2,0):
  q=sp.run([B/'time_fuse'],env=dict(os.environ,ROUTE_TL='2'),input=str(m)+'\n',capture_output=True,text=True,check=True)
  assert 'ok 1' in q.stdout
  print(q.stdout,flush=True)
  with (D/'fuseTiming.txt').open('a')as f:print('local',q.stdout.strip(),file=f)
if __name__=='__main__':
 if len(sys.argv)==1:print(len(custom()))
 elif sys.argv[1]=='compile':compileDiag()
 elif sys.argv[1]=='samples':samples()
 else:run(sys.argv[1])
