"""Record the solver's clock stream, replay it exactly, then vary one input at a time."""
from common import *
from balanced_clock import budget
from sixpace import use_recent
n='lkfixedwork'
def build():
 z=(root/'research/sources/former_names/solver_pathlk65.cpp').read_text()
 assert z.count('static double elapsed(){')==2
 z=z.replace('static double elapsed(){','static double measuredTime(){')
 z=z.replace('struct RNG{',r'''static vector<double> clockTape;
static bool replay;
static size_t nclock;
static double elapsed(){
 const size_t p=nclock++;
 if(!replay){double q=measuredTime();clockTape.push_back(q);return q;}
 if(p<clockTape.size())return clockTape[p];
 return clockTape.back()+(p+1-clockTape.size())*.0005;
}
struct RNG{''')
 z=z.replace('int main(){',r'''int main(){
 auto file=getenv("CLOCK_TRACE");
 replay=getenv("REPLAY_TRACE")!=nullptr;
 clockTape.reserve(500000);
 if(replay){
  FILE* fp=fopen(file,"rb");if(!fp)return 31;
  fseek(fp,0,SEEK_END);clockTape.resize(ftell(fp)/sizeof(double));rewind(fp);
  if(clockTape.empty()||fread(clockTape.data(),sizeof(double),clockTape.size(),fp)!=clockTape.size())return 32;
  fclose(fp);
 }''')
 assert z.count('purse.reset();closeWindows();')==1
 z=z.replace('purse.reset();closeWindows();',r'''fprintf(stderr,"%lld %lld ",(long long)iters,(long long)accepted);
 purse.reset();closeWindows();''')
 z=z.replace('fputs(buf.c_str(),stdout);',r'''fputs(buf.c_str(),stdout);
 if(!replay){
  FILE* fp=fopen(file,"wb");if(!fp)return 33;
  if(fwrite(clockTape.data(),sizeof(double),clockTape.size(),fp)!=clockTape.size())return 34;
  fclose(fp);
 }
 fprintf(stderr,"%zu %zu\n",nclock,clockTape.size());''')
 return z
folder=j/'lkfixedwork'
def run(r):
 name=r['id'];path=r['src'];samples={}
 for label,salt,trace in [('first',12345,None),('second',12345,None),('replay',12345,'first'),('alternative',8675309,'first')]:
  out=folder/(name+'_'+label+'.out');tape=folder/(name+'_'+(trace or label)+'.bin')
  env=dict(os.environ,ROUTE_TL=str(budget(r,3.6)),ROUTE_RNG=str(salt),CLOCK_TRACE=str(tape))
  if trace:env['REPLAY_TRACE']='1'
  else:env.pop('REPLAY_TRACE',None)
  with path.open('rb')as src,out.open('xb') as dst:
   q=sp.run([g/n],stdin=src,stdout=dst,stderr=sp.PIPE,env=env,timeout=30,check=True)
  log=q.stderr.decode().strip()
  report=sp.check_output([root/'bin/scorer',path,out],text=True)
  assert report.startswith('valid: yes')
  pts=float(re.search(r'^points: (\S+)',report,re.M)[1])
  samples[label]=(log,pts,digest(out))
 return name,samples
def inspect_runs(d):
 for a in ['replay','second','alternative']:
  pairs=[(r['first'],r[a])for r in d.values()]
  delta=[y[1]-x[1]for x,y in pairs]
  print(a,'same output',sum(x[2]==y[2]for x,y in pairs),'same counts',sum(x[0]==y[0]for x,y in pairs),'sum %.6f, mean absolute %.6f, max abs %.6f'%(sum(delta),st.mean(map(abs,delta)),max(map(abs,delta))),'trace overflow',sum(int(y[0].split()[-2])>int(y[0].split()[-1])for x,y in pairs))
 assert all(r['first']==r['replay']for r in d.values())
if __name__=='__main__':
 write(n,build());cc(n);use_recent()
 folder.mkdir()
 rows=profiles('balance52',1)
 with ThreadPoolExecutor(6)as pool:
  d={}
  for job in as_completed([pool.submit(run,r)for r in rows]):
   name,data=job.result();d[name]=data
   (k/'fixedwork.json').write_text(json.dumps(d,indent=1))
   print(len(d),name,data['first'][0],data['second'][0],data['first']==data['replay'])
 inspect_runs(d)
