# mkstat.py SRC.cpp OUT.cpp : instruction clock, BSTOP/WARM settings from the environment, progress lines with STAT
import sys,subprocess
src,out=sys.argv[1:3];subprocess.run(['python3','instr_clock.py',src,out],check=True)
s=open(out).read()
def rep(a,c):
    global s
    assert s.count(a)==1,(s.count(a),a);s=s.replace(a,c)
rep('  if(bm.best>top){top=bm.best;','  if(getenv("STAT"))fprintf(stderr,"pass %d W %d best %.4f free %.4f t %.3f made %.2fM evals %d K %d\\n",pass,bm.lastW,bm.best,bm.freeBest,elapsed(),bm.made/1e6,gd.evals,gd.K);\n  if(bm.best>top){top=bm.best;')
rep('  finish<WN>(cur);\n','  lastW=W;finish<WN>(cur);\n')
rep('vector<float> sk,smp;','vector<float> sk,smp;int lastW=0;')
rep('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);','   if(getenv("WARM"))WARM=atof(getenv("WARM"));if(getenv("STAT"))fprintf(stderr,"start walk t %.3f best %.4f\\n",elapsed(),100*exp(BEST_F-log(U)));anneal(cur,rng,TL*(N<50?.962:cutoff),.7);if(getenv("STAT"))fprintf(stderr,"after walk t %.3f best %.4f\\n",elapsed(),100*exp(BEST_F-log(U)));')
rep('!build(cur,TL*.36)','(getenv("NOB")?WARM=0,true:!build(cur,TL*(getenv("BSTOP")?atof(getenv("BSTOP")):.36)))')
open(out,'w').write(s)
