s=open('fin2.cpp').read()
def R(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a);s=s.replace(a,b)
R('   anneal(cur,rng,TL*(N<50?.962:.95),.7);\n','   for(int r=N<150?4:1;r;r--){double t=elapsed();net.n=0;net.next=net.start;anneal(cur,rng,t+(TL*.95-t)/r,.7);}\n')
R('  State s=BEST.p.empty()?cur:BEST;\n  polish(s,TL*0.994);\n','  if(!BEST.p.empty())cur=BEST;\n  polish(cur,TL*0.994);\n')
R('chronicle.active=mobility>.26*N*N&&M<2*N;','chronicle.active=mobility>.26*N*N&&M<2*N;')
open('fin3.cpp','w').write(s)
R('static void anneal(State&s,RNG&rng,double deadline,double heat){','static void anneal(State&s,RNG&rng,double deadline){')
R('/r,.7);}','/r);}')
open('fin3.cpp','w').write(s)
