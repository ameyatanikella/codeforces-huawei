import sys
s=open('g4.cpp').read()
def cut(a,b,keep=''):
    global s
    i=s.index(a);j=s.index(b,i);s=s[:i]+keep+s[j:]
cut('static uint16_t netEdgeFreq[505][505];','static void polish(State&s,double deadline){')
cut('  if(elapsed()>=deadline)break;\n  for(int i=0;i<N;++i){\n   int fs=N','static void considerRoute(',' }\n offerBest(s);\n}\n')
k=s.index('static void considerRoute(');j=s.index('\n}\n',k)+3;s=s[:k]+s[j:]
s=s.replace(' vector<int>firstSucc(N),lastPred(N);\n','')
open('fin0.cpp','w').write(s)
if 1:
    a='if(gd.K>(gd.pr.empty()?KMX+.2:KMX)*N)return false;';assert s.count(a)==1
    s=s.replace('static double KMX=.3;\n','').replace(a,'if(gd.K>(gd.pr.empty()?.5:.3)*N){if(!gd.pr.empty())return false;stop*=.5;warm=.2;}')
    open('fin1.cpp','w').write(s)
for f in ('fin0','fin1'):
    s=open(f+'.cpp').read()
    def R(a,b):
        global s
        assert s.count(a)==1,(s.count(a),a);s=s.replace(a,b)
    pass
    R('double heat=1.0,double mu0=0.0){','double heat){')
    R('adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);','scale*.38;')
    R('double Tend=adapt?scale*0.055:T0*1e-4;','double Tend=scale*.055;')
    R('const bool adapt=N>=20,mainPass=heat>0.5;','constexpr bool mainPass=true;')
    R('    if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);\n    else if(mu0>0.0)price=1.0+mu0*max(0.0,1.0-1.2*frac);\n','    price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);\n')
    R('if(adapt&&iters&&','if(iters&&')
    R('*(mainPass?0.019:0.003)*','*.019*')
    R('shortlist&&mainPass?fade:0.01','shortlist?fade:0.01')
    s=s.replace('if(mainPass&&shortlist','if(shortlist').replace('if(mainPass){','{',1).replace('if(heat>.5&&N>=50)','if(N>=50)').replace('if(heat>.5)start','start').replace('    if(mainPass&&(iters&4095)==0){','    if((iters&4095)==0){')
    open(f+'.cpp','w').write(s)
for f in ('fin0','fin1'):
    s=open(f+'.cpp').read()
    k=s.index('static const char*envs(');j=s.index('\n}\n',k)+3;s=s[:k]+s[j:]
    R('const double TL=atof(envs("ROUTE_TL","4.75"));','const char*tl=getenv("ROUTE_TL");const double TL=tl?atof(tl):4.75;')
    R(' RNG rng(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);',' RNG rng(32769009469546ULL);')
    R('  if(!BEST.p.empty()&&elapsed()<TL){\n   s=BEST;\n   polish(s,TL);\n  }\n','')
    s=s.replace('double low=1e5;','double low=1e5;')
    open(f+'.cpp','w').write(s)
for f in ('fin0','fin1'):
    s=open(f+'.cpp').read()
    R('   double cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.95:.95;\n','')
    R('TL*(N<50?.962:cutoff)','TL*(N<50?.962:.95)')
    R('    double tm=elapsed();\n    if(net.n)net.solve(cur,min(TL*.985,tm+TL*0.05));','    if(net.n)net.solve(cur,min(TL*.985,elapsed()+TL*0.05));')
    R(' const vector<int>&out=(!BEST.p.empty()&&validOrder(BEST.p)&&fullCost(BEST.p)<=B)?BEST.p:cur.p;',' auto&out=BEST.p.empty()?cur.p:BEST.p;')
    open(f+'.cpp','w').write(s)
