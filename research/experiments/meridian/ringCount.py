from build import *
def measure(z):
 z=replace(z,'struct ExchangeRing{','struct ExchangeRing{\n unsigned trials[16]={},screen[16]={},starts[16]={},won[16]={};')
 z=replace(z,'   if(!unused(k))return false;','   if(!unused(k))return false;trials[count]++;')
 z=replace(z,'   if(pos!=h||raw<=unit*cost||s.cost+cost>B)return false;','   if(pos!=h||raw<=unit*cost||s.cost+cost>B)return false;screen[count]++;')
 z=replace(z,'   copy(seq+l,seq+h,s.p.begin()+l);','   won[count]++;copy(seq+l,seq+h,s.p.begin()+l);')
 z=replace(z,'   int a=cuts[count-1],u=x(a);','   starts[count]++;int a=cuts[count-1],u=x(a);')
 z=replace(z,'purse.reset();closeWindows();', r'''purse.reset();closeWindows();
 for(int j=1;j<=10;j++)fprintf(stderr,"%u %u %u %u\n",ring0.starts[j],ring0.trials[j],ring0.screen[j],ring0.won[j]);''')
 return z
def under(name,group,mode):
 from panel import cases
 paths=cases(group)
 def one(path):
  with path.open() as fi:
   r=sp.run([B/name],stdin=fi,env=dict(os.environ,ROUTE_TL='.7',TRIAL=str(mode)),capture_output=True,text=True,check=True)
  return [list(map(int,q.split())) for q in r.stderr.splitlines()]
 with concurrent.futures.ThreadPoolExecutor(5)as workers:data=list(workers.map(one,paths))
 for i in range(10):
  a,b,c,d=map(sum,zip(*(row[i]for row in data if row)))
  if a and b:print(i+1,a,b,c,d,round(d/a,6),sep='\t')
if __name__=='__main__':under(*sys.argv[1:])
