import sys,csv,collections
from pathlib import Path
def report(tag,sel):
 q=collections.defaultdict(lambda:[0]*20);n=t=0
 for p in (Path('bin/sparrow')/tag).glob('*_meter.log'):
  if sel and int(p.stem[1:3])not in sel:continue
  n+=1
  for line in p.read_text().splitlines():
   if line.startswith('end '):t+=int(line.split()[1]);continue
   if len(line.split(','))!=22:continue
   s,d,*rest=map(int,line.split(','))
   for j,u in enumerate(rest):q[s,d][j]+=u
 print('groups',n,'mean iterations',round(t/n/1e6,2),'M')
 print('Q depth   rootsK   time(ms)   ns/root   win%  turn%   undo%  turns/root  width  candidates checks retry% legal%')
 for (s,d),x in sorted(q.items()):
  starts,samples,taken,total,entered,all0,f,b,turns,back,o,opts,L,BL,small,big,leg,stops,dep,tr=x
  if min(samples,total,turns)==0:continue
  print(s,d,*[round(i,2) for i in (starts/n/1e3,total*32/n/1e6,total/samples,100*taken/starts,100*f/total,100*b/total,turns/samples,L/turns,all0/samples,opts/samples,100*stops/samples,100*leg/turns)])
if __name__=='__main__':report(sys.argv[1],list(map(int,sys.argv[2:])))
