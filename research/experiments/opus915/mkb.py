import sys
s=open(sys.argv[1]).read().replace("static double WARM=.5;","static double WARM=getenv(\"WARM\")?atof(getenv(\"WARM\")):.5;")
def R(a,b):
    global s
    assert s.count(a)==1,(s.count(a),a);s=s.replace(a,b)
R("static double KMX=.3;","""static double ev(const char*k,double d){const char*x=getenv(k);return x?atof(x):d;}
#define EV(n,d) n=ev(#n,d)
static double EV(KMX,.3),EV(BK,140),EV(SF,.5),EV(ONE,0),EV(R0,6),EV(S0,12),EV(T0,8),EV(RE0,80),EV(RR0,1),EV(RS0,5),EV(R1,3),EV(S1,12),EV(T1,8),EV(RE1,80),EV(RR1,1),EV(RS1,5),EV(B0,20),EV(W0,100),EV(SOFT,.3);
static bool DBG=getenv("DBG");""")
R("gd.setBeta(20);gd.sweep(pass?3:6,12,8,.6);\n  bm.stop=pass?stop:0;","""const bool x=gd.K>=BK,big=pass||(x&&ONE);if(x){bm.resolveEvery=pass?RE1:RE0;bm.RS=pass?RS1:RS0;bm.RR=pass?RR1:RR0;bm.soft=SOFT;}gd.setBeta(20);x?gd.sweep(pass?R1:R0,pass?S1:S0,pass?T1:T0,.6):gd.sweep(pass?3:6,12,8,.6);if(DBG)fprintf(stderr,"g t %.3f evals %d;",elapsed(),gd.evals);
  bm.stop=big?stop:0;""")
R("for(int w=pass?30000:100;;","for(int w=big?30000:x?W0:100;;")
R("if(bm.best>top){top=","if(DBG)fprintf(stderr,\"pass %d best %.4f free %.4f t %.3f K %d made %lld evals %d;\",pass,bm.best,bm.freeBest,elapsed(),gd.K,bm.made,gd.evals);if(bm.best>top){top=")
R("if((pass&&top>0)||elapsed()>stop)break;","if((big&&top>0)||elapsed()>stop)break;")
R("build(cur,TL*.5)","build(cur,TL*(gdK()>=BK?SF:.5))")
R("static bool build(State&cur,double stop){","static int gdK(){int m=0;for(int k=0;k<N;k++){int c=0;for(int j=0;j<N;j++)c+=lo[j]<=k&&hi[j]>=k;m=max(m,c);}return m;}\nstatic bool build(State&cur,double stop){")
open(sys.argv[2],'w').write(s)
