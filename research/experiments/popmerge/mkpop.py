#!/usr/bin/env python3
"""mkpop.py donor.cpp popx.cpp : setup once, KD short anneals from a clean search state, then one merging anneal"""
import sys
s=open(sys.argv[1]).read()
def r(a,b):
    global s
    assert s.count(a)==1,(a[:80],s.count(a));s=s.replace(a,b)
r('int main(){\n','''static void clearSearch(){
 memset(dead,0,sizeof dead);memset(coalFwd,0,sizeof coalFwd);memset(coalBwd,0,sizeof coalBwd);
 memset((void*)&memo,0,sizeof memo);memset((void*)&reply,0,sizeof reply);
 auto fresh=[](auto&x){typedef typename remove_reference<decltype(x)>::type T;x.~T();new((void*)&x)T();};
 memset(tide.full,0,sizeof tide.full);tide.at=2048;
 fresh(memory0);fresh(flow);fresh(drift);fresh(purse);fresh(filter0);fresh(relief);
 net.n=0;net.next=net.start;tick=0;BADN=0;
}
static void unflip(unsigned shortlist){
 if(!mirrored)return;
 static WindowPenalty w;State t=BEST;fill_n(w.multiplier,N,4);w.init(t);mirror(t,w,shortlist);
}
int main(){
''')
r('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);\n','''   {
    int kd=atoi(envs("KD","0"));double dl=atof(envs("DL","0"))*TL;
    if(kd&&N>=50&&cur.cost<=B){
     State begin=cur,top=BEST;double topF=BEST_F;vector<vector<int>>got;
     unsigned sl=1;{int arcs=0;for(auto&x:succ)arcs+=x.size();sl=4*arcs<N?6:13;}
     double keepF=FR0;FR0=0;
     for(int k=0;k<kd;k++){
      clearSearch();BEST=State();BEST_F=-numeric_limits<double>::infinity();
      State c=begin;anneal(c,rng,elapsed()+dl,.7);
      unflip(sl);
      if(getenv("STAT"))fprintf(stderr,"donor %d F %.6f t %.3f valid %d\\n",k,BEST_F,elapsed()/TL,(int)validOrder(BEST.p));
      got.push_back(BEST.p);if(BEST_F>topF)top=BEST,topF=BEST_F;
      slotPrices();edgePrices(1.0/QG_EST);makeCandidates();
     }
     clearSearch();FR0=keepF;DON=got;BEST=top;BEST_F=topF;cur=top;
    }
   }
   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
''')
open(sys.argv[2],'w').write(s)
