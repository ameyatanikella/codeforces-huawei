"""mks.py OUT [HEADER] : hyb3s test build with the mass-swap move; env AN calls per block, AK blocks, AS/AE start/end, AT noise, AC share of its time that counts"""
import sys,subprocess as sp
s=open('hyb3w.cpp').read();g=open(sys.argv[2] if len(sys.argv)>2 else 'shuffle.h').read()
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a);s=s.replace(a,b)
chk='''#define CHECKSTATE if(getenv("CHECK")){ll G,E;fullGEi(s.p,G,E);int tot=0;for(int i=0;i<N;i++)tot+=w.multiplier[s.p[i]]*WindowPenalty::distance(s.p[i],i);bool ok=G==s.Gi&&E==s.Ei&&fullCost(s.p)==s.cost&&(w.freeAll||tot==w.total);\\
   for(int v=0;v<N;v++)for(int y:succ[v])if(s.pos[v]>=s.pos[y])ok=false;\\
   vector<char>f(N);for(int i=0;i<N;i++){if(f[s.p[i]]||s.pos[s.p[i]]!=i||(i+1<N&&s.link[s.p[i]]!=junction[s.p[i]][s.p[i+1]]))ok=false;f[s.p[i]]=1;}\\
   if(w.total){int z=0;for(int i=0;i<N;i++){if(w.prefix[i]!=z)ok=false;z+=w.D[i];}if(w.prefix[N]!=z)ok=false;}\\
   if(!ok){fprintf(stderr,"BAD state after %ld: G %d E %d cost %d pen %d/%d L %d m %d\\n",cyc,G==s.Gi,E==s.Ei,fullCost(s.p)==s.cost,tot,w.total,L,m);exit(3);}}
'''
r('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){',chk+g+'static int AN=atoi(envs("AN","0")),AK=atoi(envs("AK","128")),AEV=atoi(envs("AEV","1"));static double AS=atof(envs("AS",".05")),AE=atof(envs("AE",".95")),AT=atof(envs("AT","1")),AC=atof(envs("AC","1"));\nstatic void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){')
r('   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))','   if(soft&&AN&&frac>=AS&&frac<AE&&(iters>>8)%AEV==0){double t9=elapsed();for(int j=0;j<AN;j++)if(int z=mixer.run(s,win,localChain,invT,price,pressure,AK,AT)){accepted+=z;tide.record(s);if(!win.total)offerBest(s);}t9=elapsed()-t9;mixer.time+=t9;FREEC+=(1-AC)*t9;}\n   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))')
a=' string buf;\n';i=s.rindex(a);s=s[:i]+' if(getenv("STAT"))fprintf(stderr,"shuffle calls %ld changed %ld blocks %.0f cycles drawn %ld applied %ld agents %ld (%.1f per call) predicted %.2f real %.2f per call, share %.3f\\n",mixer.calls,mixer.moved,double(mixer.items)/max(1l,mixer.calls),mixer.ncyc,mixer.cyc,mixer.agents,double(mixer.agents)/max(1l,mixer.calls),mixer.guess/max(1l,mixer.calls),mixer.real_/max(1l,mixer.calls),mixer.time/elapsed());\n'+s[i:]
o=sys.argv[1];open(o+'.cpp','w').write(s)
sp.run(['python3','mkstat2.py',o+'.cpp','g_'+o+'.cpp'],check=True)
s=open('g_'+o+'.cpp').read();r('(beamFrom>=0?i-beamFrom:0)))/IRATE;}','(beamFrom>=0?i-beamFrom:0)))/IRATE-FREEC;}');r('static double IRATE=','static double FREEC=0;static double IRATE=');open('g_'+o+'.cpp','w').write(s)
