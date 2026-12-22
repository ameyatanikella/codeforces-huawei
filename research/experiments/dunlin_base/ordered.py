"""Use the small models fit to paired continuation labels.
Scores order extensions only. No learned value enters acceptance, the paid objective,
feasibility checks, or output. The intercept compensates for shifts in absolute scale.
"""
from lab import *
from terms import coef
def build(z,m=None):
 live=m is None
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,b)
 if live:
  sub(' propagateWindows();',' propagateWindows();ranker.mode=atoi(envs("STUDY","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"ranked %ld %ld %lld %lld %lld %lld %lld\\n",iters,accepted,ranker.called,ranker.admitted,ranker.tries,ranker.wins,ranker.skips);
 purse.reset();closeWindows();''')
 def dbg(t):return t if live else ''
 a='static bool retried;'
 ab='int mode=0;long long called=0,admitted=0,tries=0,wins=0,skips=0;'if live else f'static constexpr int mode={m};'
 q='''struct Alternative{
 FLAGS
 double fraction;
 static inline constexpr double cfg[][11]={WEIGHTS};
 bool active()const{
  return mode&&(!(mode&32)||fraction>.29)&&(!(mode&128)||fraction<.76);
 }
} ranker;
'''.replace('FLAGS',ab)
 ids=[0,1,2] if live else [(m&3)-1]
 q=q.replace('WEIGHTS',','.join('{'+','.join(map(str,coef(i)))+'}' for i in ids))
 sub(a,q+a)
 sub('double frac=(t-start)*invDur;fraction=frac;','double frac=(t-start)*invDur;fraction=frac;ranker.fraction=frac;')
 sub('  double best=depth?-extension:0.,remain=0;','''  const int policy=ranker.mode;
  bool reweight=depth&&ranker.active();
  bool keep=reweight&&(policy&64);
  double best=keep?-6.*scal:depth?-extension:0.,remain=0;''')
 sub(' if(depth==prevDepth)retried=false;',' if(depth==prevDepth)retried=false;'+dbg('++ranker.called;'))
 a='''    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});
    gain+=min(ceiling,weightR*opt);
    if(gain<=(branch?second:best))continue;
    int x=s.p[L],y=s.p[D-1];
    if(tick-dead[x][y]<timeoutR)gain-=caution*scal;'''
 rep='''    double a0=weak(xi,yj),a1=weak(xj,yk),a2=weak(xk,yi);
    double opt=max({a0,a1,a2}),refund=min(ceiling,weightR*opt);
    if(!reweight&&gain+refund<=(branch?second:best))continue;
    int x=s.p[L],y=s.p[D-1];
    bool prior=tick-dead[x][y]<timeoutR;
    double oldScore=gain+refund-caution*scal*prior;
    if(reweight){
     if(keep&&oldScore<=-extension)continue;
     const double *co=ranker.cfg[INDEX];
     double med=a0+a1+a2-opt-min({a0,a1,a2});
     double bad=max({weak(xi,yi),weak(xj,yj),weak(xk,yk)});
     double det=co[0]*refund+co[1]*opt+co[2]*med+co[3]*bad+co[4]*bonus+co[5]*h.dC*price*INV_B;
     det+=scal*(co[6]*(D-L)/N+co[7]*(min(C-L,D-C)==1)+co[8]*prior+co[10]*(policy&16?.53:1.));
     double target=gain+min(ceiling,det);
     gain=(policy&4)?.52*oldScore+.48*target:target;
     if(!(policy&8)&&gain>(branch?second:best)){
      unsigned code=memo.mark(s,h);
      auto&r=memo.saved[code>>16];
      if(r.when&&r.key==code&&tide.at-r.when<4800&&val<=r.room+.024*scal){
       SKIP
       gain+=co[9]*scal;
      }
     }
    }else gain=oldScore;'''.replace('INDEX','(policy&3)-1'if live else '0').replace('SKIP',dbg('++ranker.skips;'))
 sub(a,rep)
 if live:
  sub('    if(gain>best){','    ++ranker.admitted;if(gain>best){')
  sub('   Reply::Trial way=reply.record(s,more,g);','   ++ranker.tries;Reply::Trial way=reply.record(s,more,g);')
  sub('    if(chainStep(s,w,more,remain,price,pressure,depth-1)){reply.write(way);return true;}', '    if(chainStep(s,w,more,remain,price,pressure,depth-1)){++ranker.wins;reply.write(way);return true;}')
 return z
def stats(tag):
 data=read([tag])
 for n in sorted(next(iter(data.values()))):
  if not n.startswith('ordered:'):continue
  xs=[list(map(int,next(l for l in (g/k/(c+'_'+n+'.log')).read_text().splitlines()if l.startswith('ranked ')).split()[1:]))for k,c in data]
  it,ac,c,a,u,w,h=map(sum,zip(*xs))
  print(n,'M iters %.1f accepted %.2f calls %.2f tries %.2f won %.2f%% skips %.2f'%(it/1e6,ac/1e6,c/1e6,u/1e6,100*w/u,h/1e6),flush=True)
if __name__=='__main__':
 new('ordered',build(base()));compile_all('ordered')
 opts=[0,1,2,3,5,6,7,9,10,13,17,19,33,37,65,66,71,77,129,133]
 trial('ordered_a','five',1,['ordered:'+str(i)for i in opts],2.5,2998)
 stats('ordered_a');report(['ordered_a'])
