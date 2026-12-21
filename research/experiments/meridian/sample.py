from north import *
from panel import cases
from cpu import cpu
def instrument(z):
 z=replace(z,'static bool chainStep(State&',(D/'sample.inc').read_text()+'static bool chainStep(State&')
 z=replace(z,' if(v==w.forbidden)return false;\n turn(s,w,m,v);', ''' if(v==w.forbidden)return false;
 ++seenSteps;
 Sample sample;Sample::Guard g0(sample,s);
 sample.record(s,w,m,v,room,pressure,price,depth);
 turn(s,w,m,v);''')
 z=replace(z,' unsigned index=memo.mark(s,m);',' ++chainCount;\n unsigned index=memo.mark(s,m);')
 z=replace(z,'    turn(s,w,h,p);return true;','    turn(s,w,h,p);++successes;return true;')
 z=replace(z,'  if(more.b){\n   Reply::Trial way=', '''  if(more.b&&backup.b&&mixLog&&measureRng.range(4)==0){
   swap(more,backup);swap(remain,credit);
   arg1=s.p[more.a];arg2=s.p[more.c];
  }
  if(more.b){
   Reply::Trial way=''')
 z=replace(z,'  extension=recovery/invT;\n  Move m;','  stageFrac=fraction;stageHeat=1./(scal*invT);\n  extension=recovery/invT;\n  Move m;')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n mixLog=atoi(envs("TRIAL","0"));')
 return cpu(z.replace('limitR=.50;','limitR=.34;'))
def gather(root,group,tl):
 sub=B/root;sub.mkdir()
 inputs=cases(group)
 def job(x):
  i,p=x;e='captureN' if i&1 else 'capture'
  out=sub/(str(i)+'.out');dest=sub/(str(i)+'.dat')
  with p.open()as f,out.open('w') as o,dest.open('wb')as y:
   q=sp.run([B/e],stdin=f,stdout=o,stderr=y,env=dict(os.environ,ROUTE_TL=tl,TRIAL=str((i>>1)&1)),check=True,timeout=65)
  sp.check_output([B/'scorer',p,out])
  assert dest.stat().st_size%160==0
  return str(i),p,e,(i>>1)&1,dest.stat().st_size//160
 with (D/(root+'.tsv')).open('x')as s,concurrent.futures.ThreadPoolExecutor(5)as ex:
  n=0
  for row in ex.map(job,enumerate(inputs)):
   print(*row,sep='\t',file=s,flush=True);n+=row[-1]
 print('logged',len(inputs),'cases',n,'rows')
if __name__=='__main__':
 raw={'capture':instrument(kagu()),'captureN':instrument(corrected(source(),1))}
 if len(sys.argv)==1:print({k:len(v)for k,v in raw.items()})
 elif sys.argv[1]=='build':many(raw)
 else:gather(*sys.argv[1:])
