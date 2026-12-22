from common import *
def build():
 z=base()
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&',source('guided')+'static double guideLimit(){return guide.touched?2.2:.72;}\nstatic void anneal(State&' )
 sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  guide.mode=atoi(envs("STUDY","0"));
  recent.count=''')
 sub('    reflect+=.25;adjustAt=frac;', '    guide.restart();reflect+=.25;adjustAt=frac;')
 sub('    adjustAt=frac+.052;', '    guide.release();adjustAt=frac+.052;')
 sub('    if((iters&8191)==0)updateCoalitions(s,rng);', '''    if((iters&8191)==0)updateCoalitions(s,rng);
    if(soft&&(iters&4095)==0)guide.walk(s,frac,invT);''')
 sub('static bool retried;', 'static double guideLimit();\nstatic bool retried;')
 sub('if(rem+pressure*d+.72*scal<=bound)continue;', 'if(rem+pressure*d+guideLimit()*scal<=bound)continue;')
 sub('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     // A failure returns to precisely the same order. On success the
     // displaced arcs are gone so their counters no longer apply.
     guide.signal(s,m,true);
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){''')
 sub('      tide.record(s);++accepted;if(!win.total)offerBest(s);\n     }','''      tide.record(s);++accepted;if(!win.total)offerBest(s);
     }else guide.signal(s,m,false);''')
 sub('purse.reset();closeWindows();',r'''guide.restart();fprintf(stderr,"gls %ld %ld %ld %ld %.7f\n",iters,guide.picks,guide.stubborn,guide.fixed,guide.spent);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 from balanced_clock import test as trial
 n='lkguided2';write(n,build());cc(n)
 modes=[0,1,2,16,64,128,1024,8192,32768,65536,65537,65538,65540,65552,65568,65792,196608,327680]
 tag='lkguided_a'
 trial(tag,'balance6',1,[n+':'+str(i)for i in modes]+['judge403035776','pathlk20','pathlk15'],3.6,909625)
 for i in modes:
  vals=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  print(i,*[round(a*b,3)for a,b in zip(map(st.mean,zip(*vals)),[1e-6,.001,.001,.001,1e3])])
 report([tag])
