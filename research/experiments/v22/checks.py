from pathlib import Path
s=Path('../v21/verify.cpp').read_text()
s=s[:s.index('   for(int dir=0;')] + '''   propagateWindows();slotPrices();
   for(int u=0;u<N;u++){
    ll mi[10],vmin=1LL<<61;
    fill_n(mi,N,vmin);
    for(int mask=0;mask<1<<N;mask++)if(!(mask>>u&1)){
     bool ok=true;ll cost=0;int slot=__builtin_popcount(mask);
     if(slot<lo[u]||slot>hi[u])continue;
     for(int v=0;v<N;v++)if(v!=u){
      if(mask>>v&1){
       if(isAnc(v,u)||lo[v]>=hi[u])ok=false;
       cost+=O[v]*PIN[u];
      }else{
       if(isAnc(u,v)||hi[v]<=lo[u])ok=false;
       cost+=O[u]*PIN[v];
      }
     }
     if(ok)mi[slot]=min(mi[slot],cost),vmin=min(cost,vmin);
    }
    for(int k=lowP[u];k<=highP[u];k++)assert(mi[k]-vmin==prof[u][k]);
    for(int v=0;v<N;v++)if(canBeAdj(u,v)){
     ll b=1LL<<61;
     for(int k=lowP[u];k<=highP[u];k++)if(k+1>=lowP[v]&&k+1<=highP[v])b=min(b,prof[u][k]+prof[v][k+1]);
     if(b<(1LL<<61))assert(fabs(b*INV_B-tax[u][v])<1e-15);
    }
   }
   for(int K:{2,2+g.range(N-1),N}){
    vector<int>r=p;double val=a.F();
    auto enumerate=[&](auto&&self,int i)->void{
     if(i>=N){if(validOrder(r))val=max(val,scoreF(r));return;}
     r[i]=i;self(self,i+1);
     for(int j=i+1;j<N&&j<i+K;j++){
      int k=i;
      for(int u:q)if(i<=u&&u<=j)r[k++]=u;
      if(k<N)r[k]=k;
      self(self,j+2);
     }
    };
    enumerate(enumerate,0);
    State z=a;splice(z,t,1e8,K,1);
    assert(validOrder(z.p));assert(abs(z.F()-val)<1e-10);++cases;
   }
  }else{
   propagateWindows();slotPrices();toll=.45;edgePrices(1./U);makeCandidates();initQ(12);updateCoalitions(a,g);
   share=1;period=4;clockR=run%4;corridor(a);damp=.32;localcost=.25;lockstep=.08;shove=.01;recoil=.03;tax2=.07;
   for(int i=0;i<N;i++){rerank(a,i);fillQ(i,12);}
''' + s[s.index('   for(int it=0;it<2000;it++){'):]
Path('verify.cpp').write_text(s)
s=Path('../v21/oracle.py').read_text().replace("('v20','v21')","('v20','v21','v22')").replace('160/160','240/240').replace('ic21','ic22')
Path('oracle.py').write_text(s)
s=Path('../v21/validation.sh').read_text().replace('ic21','ic22').replace('finalbuild.py','pack.py').replace('/v21','/v22').replace('set -eu','set -euo pipefail')
s=s.replace('g++ -O2 -std=c++20 -march','g++ -O1 -std=c++20 -march')
Path('validation.sh').write_text(s+'python3 oracle.py | tee oracle.log\n')
