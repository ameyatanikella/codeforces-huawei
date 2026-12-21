from thin import *
from bench import *
def instrument():
 z=one(lean(),'static void anneal(','''struct Orbit{
 FILE *fp=nullptr;
 unsigned short line[512];
 void enter(){fp=fopen(envs("TRACE",""),"wb");}
 void log(const State&s,double f){
  if(!fp)return;
  line[0]=int(clamp(60000*f,0.,60000.));
  for(int k=0;k<N;k++)line[k+1]=s.p[mirrored?N-1-k:k];
  fwrite(line,sizeof(short),N+1,fp);
 }
 void close(){if(fp)fclose(fp);fp=nullptr;}
} orbit;
static void anneal(''')
 z=one(z,' for(;;iters++){',' orbit.enter();\n for(;;iters++){')
 z=one(z,'   double frac=(t-start)*invDur;fraction=frac;','''   double frac=(t-start)*invDur;fraction=frac;
   if(!(iters&2047))orbit.log(s,frac);''')
 z=one(z,'purse.reset();closeWindows();','orbit.close();purse.reset();closeWindows();')
 return z
def onejob(row):
 tag,c,p=row
 key=tag+'_'+c.replace('/','-')
 n=int(c.split('_N')[-1])
 dest=B/'orbits'/(key+'.bin');out=dest.with_suffix('.out')
 if n<60:return
 if dest.is_file()and dest.stat().st_size and dest.stat().st_size%(2*(n+1))==0:return
 with p.open()as f,out.open('w')as g:
  sp.run([B/'orbit'],stdin=f,stdout=g,env=dict(os.environ,TRACE=str(dest),ROUTE_TL='2.13'),stderr=sp.PIPE,check=True,timeout=16)
 if not dest.is_file():return
 sp.check_output([B/'scorer',p,out])
 if dest.stat().st_size%(2*(n+1)):raise ValueError(key)
def trace():
 (B/'orbits').mkdir(exist_ok=True)
 jobs=[]
 for tag in ['intro','hold1','speed1','policy1']:
  cases=sorted(set(r['case']for r in csv.DictReader((D/(tag+'.csv')).open())))
  for k in cases:
   if tag not in ('intro',) and int(k.split('/p')[1][:2])%3!=1:continue
   p=next((root/(k+'.in'))for root in dirs if (root/(k+'.in')).exists())
   jobs.append((tag,k,p))
 with ThreadPoolExecutor(7)as pool:list(pool.map(onejob,jobs))
 print('recorded',len(jobs),'orbits')
if __name__=='__main__':
 if sys.argv[1]=='build':build('orbit',instrument())
 if sys.argv[1]=='trace':trace()
