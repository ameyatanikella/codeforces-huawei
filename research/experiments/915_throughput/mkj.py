"""mkj.py OUT : hyb3w + regroup.h with settings from the environment"""
import sys
s=open('hyb3w.cpp').read();g=open(sys.argv[2] if len(sys.argv)>2 else 'regroup.h').read()
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a);s=s.replace(a,b)
r('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){',g+'static int JN=atoi(envs("JN","0")),JM=atoi(envs("JM","6")),JG=atoi(envs("JG","2")),JL=atoi(envs("JL","2"));static double JS=atof(envs("JS",".3")),JT=atof(envs("JT","1"));\nstatic void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){')
r('   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))','   if(soft&&JN&&frac>=JS&&frac<.958)for(int j=0;j<JN;j++)if(regroup.run(s,win,localChain,invT/JT,price,pressure,JM,JG,JL)){++accepted;tide.record(s);if(!win.total)offerBest(s);}\n   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))')
r(' int hist[505];\n',' int hist[505];regroup.cutoff=atof(envs("JC","1e-30"));\n')
a=' string buf;\n';i=s.rindex(a);s=s[:i]+' if(getenv("STAT"))fprintf(stderr,"regroup calls %ld changed %ld applied %ld pieces %.1f states %.0f gain per call %.2e\\n",regroup.calls,regroup.tried,regroup.moved,double(regroup.sizes)/max(1l,regroup.calls),double(regroup.states)/max(1l,regroup.calls),regroup.won/max(1l,regroup.calls));\n'+s[i:]
open(sys.argv[1],'w').write(s)
