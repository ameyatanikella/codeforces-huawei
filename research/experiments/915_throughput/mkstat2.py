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
rep('!build(cur,TL*.36)','(KMX=envd("KMX",KMX),WARM=envd("WARM",WARM),!build(cur,TL*envd("BSTOP",.36)))')
rep('if(getenv("WARM"))WARM=atof(getenv("WARM"));','')
rep('static double KMX=','static double envd(const char*k,double v){const char*e=getenv(k);return e?atof(e):v;}\nstatic double KMX=')
# the clock counts beam work at its real price on the judge
rep('static double elapsed(){static bool init','static double beamFrom=-1,beamSum=0,BW=.57;static void beamOn(){beamFrom=instrNow();}static void beamOff(){beamSum+=instrNow()-beamFrom;beamFrom=-1;}\nstatic double elapsed(){static bool init')
rep('++EC;return instrNow()/IRATE;','++EC;double i=instrNow();return (i+BW*(beamSum+(beamFrom>=0?i-beamFrom:0)))/IRATE;')
rep('gd.start(1/(Qsum+88.*(N-1)));if','beamOn();struct Off{~Off(){beamOff();}}off_;gd.start(1/(Qsum+88.*(N-1)));if')
open(out,'w').write(s)
