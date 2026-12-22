from common import *
from sixpace import use_recent
from balanced_clock import test
from collections import defaultdict
n='lkcells2'
def build():
 z=(root/'research/sources/former_names/solver_pathlk47.cpp').read_text()
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static inline void turn(State&s,',source('timetrace')+'static inline void turn(State&s,')
 sub('if(w.freeAll){applyMove(s,m);return;}', 'if(auto x=WhereTime::live)++x->turn,x->moved+=m.c+1-m.a;\n if(w.freeAll){applyMove(s,m);return;}')
 sub(' if(depth==prevDepth)retried=false,extraSteps=8;',' if(auto x=WhereTime::live)++x->call;\n if(depth==prevDepth)retried=false,extraSteps=8;')
 sub('     --extraSteps;', '     if(auto x=WhereTime::live)++x->extra;\n     --extraSteps;')
 sub('  extension=recovery/invT;\n  Move m;', '''  extension=recovery/invT;
  int block=iters%GRate==0?0:(rng.s>>60)<1?1:(rng.s>>60)>=15?4:int((rng.s>>48)&15)<chance?2:3;
  WhereTime::Measure tracing(locationStats,s,iters,block,fraction);
  WhereTime::live=&tracing;
  Move m;''')
 sub('     prevDepth=fraction>=origin?layers:0;', '     tracing.root+=5;prevDepth=fraction>=origin?layers:0;')
 sub('purse.reset();closeWindows();', 'locationStats.print(N);purse.reset();closeWindows();')
 return z
def report(tag='lkcells_a'):
 rows=[]
 for file in sorted((g/tag).glob('*_'+n+'.log')):
  for line in file.read_text().splitlines():
   if not line.startswith('task '):continue
   row=list(map(float,line.split()[1:]))
   rows.append([file.stem,int(row[0]),int(row[1]),*row[2:]])
 assert rows
 cols='case epoch origin attempts calls turns moved success records reopen ns net up record'.split()
 with (k/(tag+'.csv')).open('w')as dst:
  writer=csv.writer(dst);writer.writerow(cols);writer.writerows(rows)
 for a,b in [(0,10),(0,3),(3,7),(7,10)]:
  sub=[r for r in rows if a<=r[1]<b]
  ns=sum(r[10] for r in sub)
  print(a,b,'src work% attemptsM success% timePerSuccessUs turnsWin positions/turn calls/Win net up record')
  for i in range(10):
   p=[r[3:]for r in sub if r[2]==i]
   if not p:continue
   m,c,t,u,w,d,e,l,v,x,y=map(sum,zip(*p));scale=1./len(set(r[0] for r in sub))
   print('%5s %4.1f %5.2f %6.3f %6.2f %4.1f %4.1f %4.1f %+.5f %.5f %.5f'%(['bath','four','fan','quick','misc'][i%5]+('R'if i>=5 else ''),100*l/ns,m*scale/1e6,100*w/m,32*l/max(1,w)*1e-3,t/max(1,w),u/max(t,1),c/max(w,1),v*scale,x*scale,y*scale))
if __name__=='__main__':
 if len(sys.argv)<2:
  from sequential import run
  run('orthobundle')
  use_recent();write(n,build());cc(n)
  test('lkcells_a','balance62',1,[n,'judge403035776','pathlk47','pathlk65'],3.6,6623874)
 report()
