from matched import compare as paired_run
from marchrelease import deepMove
from extensions import *
from balanced_clock import test
n='lkforkwalk'
def build(mode=None,parent=None):
 z=parent or deepMove(32)
 v=source('forkwalk')
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,b)
 if mode is not None:
  v=v.replace(' int plan=0;',f' static constexpr int plan={mode};')
  v=cut(v,' long checkpoints=',' int count()')
  v=cut(v,' void check(const State&',' double schedule(')
  v=cut(v,'  if(plan&65536)check(s,w);\n  if(!lane)','  lane=k;')
  v=v.replace('  if(plan&65536)check(s,w);','').replace('++checkpoints;','')
 sub('static void anneal(State&s',v+'static void anneal(State&s')
 sub('double frac=(t-start)*invDur;fraction=frac;', '''double wall=(t-start)*invDur;
   bool jump=false;
   double frac=soft?forks.schedule(wall,s,win,adj,control,ema,pressure,jump):wall;
   fraction=frac;
   if(jump){
    adjustAt=frac;
    high=-1.e60;feasibleSamples=0;last=accepted;
    for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1);
    refreshValues(s);refreshBad(s);
    tide.record(s);
    price=1.+initprice*extra*max(0.,1.-frac/pEnd);
    pressure=scale*.075*.25*control*pow(2.0/.075,frac*frac/(stopsoft*stopsoft));
    invT=1./(T0*pow(Tend/T0,frac)*exp(adj));
   }''')
 for a,b in [('soft&&frac>=reflect&&frac<.956','soft&&wall>=reflect&&wall<.956'),('if(!net.n&&frac>=net.next)','if(!net.n&&wall>=net.next)'),('net.save(s,frac);','net.save(s,wall);'),('shortlist&&frac>=nextMerge&&frac<.975','shortlist&&wall>=nextMerge&&wall<.975')]:sub(a,b)
 if mode is None:
  sub(' static Pivot dual;RNG pivotRng',' forks.plan=atoi(envs("STUDY","0"));\n static Pivot dual;RNG pivotRng')
  sub('purse.reset();closeWindows();',r'''auto& ff=forks;
 if(ff.plan&65536)ff.check(s,win);
 fprintf(stderr,"branch %ld %ld %d %d %ld %ld %ld %ld %.10f %.10f %.10f %.10f\\n",iters,accepted,ff.lane,ff.winner,ff.checkpoints,ff.checks,ff.divergent,ff.rawWins,100*exp(ff.started)/U,100*exp(ff.firstLegal)/U,100*exp(ff.finalLegal)/U,100*exp(BEST_F)/U);
 purse.reset();closeWindows();'''.replace('\\\\n','\\n'))
 else:assert all(q not in z for q in ['abort();','STUDY','fprintf(stderr'])
 return z
def stats(tag):
 for arm in sorted(next(iter(read([tag]).values()))):
  if not arm.startswith(n+':'):continue
  obs=[list(map(float,path.read_text().split()[1:])) for path in (g/tag).glob('*_'+arm+'.log')]
  x=list(map(st.mean,zip(*obs)))
  print(arm,'steps %.2fM checks %.0f later %.2f bestAfterFirst %+.4f polish %+.4f'%(x[0]/1e6,x[5]*len(obs),st.mean(y[3]>0 for y in obs),25*(x[10]-x[9]),25*(x[11]-x[10])))
def proof():
 tag='lkforkwalkproof'
 write(n,build());cc(n)
 trial(tag,'balance50',1,[n+':'+str(65536+t)for t in [1,4,8,16,32,64,128,256,512,1024,2048,8192,32768,131072]],.83,564510,include={1,3,4,5,6,7,8,10,11,12,13,15,16,17,18,20,21,23,24})
 stats(tag)
def pilot():
 assert len(read(['lkforkwalkproof']))==19
 tag='lkforkwalk_a'
 from sixpace import use_recent
 use_recent()
 arms=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,8192,16384,32768,131072,72,80,84,96,264,288,584,2112,32832,131144]
 test(tag,'balance50',0,[n+':'+str(t) for t in arms]+['judge403035776']+['pathlk'+str(v)for v in [36,47,55,61,65,68,71]if(g/('pathlk'+str(v))).exists()],3.6,589311)
 stats(tag);report([tag])
if __name__=='__main__':
 from sequential import run
 proof();pilot()
 run('branchtest')
