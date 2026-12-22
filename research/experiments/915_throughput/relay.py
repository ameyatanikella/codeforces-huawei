#!/usr/bin/env python3
"""relay.py SRC OUT: short searches -> archive -> combining search."""
import sys
s=open(sys.argv[1]).read();crowd='double quality[16]{};' in s
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(a[:90],s.count(a)); s=s.replace(a,b)
r('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){','''static vector<vector<int>>donors;
static double lead=0,hold=0;
static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){''')
r('   double frac=(t-start)*invDur;fraction=frac;','   double frac=lead+(1-lead)*(t-start)*invDur;fraction=frac;')
save='recent.save(t,t.F())' if crowd else 'recent.save(t)'
r('  fill_n(coalBwd,N,1);\n }','''  fill_n(coalBwd,N,1);
  if(lead>0){
   for(int i=0;i<FILL;i++){State t;auto q=donors[i%donors.size()];if(mirrored)reverse(q.begin(),q.end());t.init(q);'''+save+''';}
   chronicle.index();
  }
 }''')
sv='      recent.save(peak,high);chronicle.index();' if crowd else '      recent.save(peak);chronicle.index();'
r(sv,'      if(lead==0||frac>=hold)'+sv.strip().replace('chronicle.index();','')+'chronicle.index();')
r(' double reflect=.385;',' double reflect=.385;while(reflect<lead)reflect+=.25;')
r(' double nextMerge=.625;',' double nextMerge=.625;while(nextMerge<lead)nextMerge+=.085;')
r('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);\n','''   const double stop=TL*(N<50?.962:cutoff);
   static int KM=atoi(envs("KM","4"));static double PHI=atof(envs("PHI",".48")),FR=atof(envs("FR",".3")),HO=atof(envs("HO",".7"));
   if(KM>0&&N>=80&&cur.cost<=B){
    const vector<int>origin0=cur.p;
    const double t0=elapsed(),each=(stop-t0)*PHI/KM;
    double top=-1e99;vector<int>lead0;
    for(int i=0;i<KM;i++){
     if(i){edgePrices(1.0/QG_EST);makeCandidates();}
     auto q=origin0;if(mirrored)reverse(q.begin(),q.end());
     State a;a.init(q);
     BEST=State{};BEST_F=-1e99;
     renew();
     anneal(a,rng,t0+each*(i+1),.7);
     q=BEST.p;if(mirrored)reverse(q.begin(),q.end());
     donors.push_back(q);
     if(BEST_F>top)top=BEST_F,lead0=q;
    }
    renew();edgePrices(1.0/QG_EST);makeCandidates();
    if(mirrored)reverse(lead0.begin(),lead0.end());
    cur.init(lead0);BEST=cur;BEST_F=cur.F();lead=FR;hold=HO;
   }
   anneal(cur,rng,stop,.7);
''')
r('int main(){\n','''static void renew(){
 memory0=Survival{};flow=Flow{};drift.at=0;drift.ema=-1;relief.base=0;
 net.n=0;net.next=net.start;filter0=Filter{};
 for(auto&a:dead)fill_n(a,505,-99);
}
int main(){
''')
r('static vector<vector<int>>donors;','static vector<vector<int>>donors;static const int FILL=atoi(envs("FILL","16"));')
open(sys.argv[2],'w').write(s)
