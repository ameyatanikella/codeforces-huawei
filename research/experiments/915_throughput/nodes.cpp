#include <bits/stdc++.h>
using namespace std;struct R{float lev,room,low,frac,kind,room0,tr,sv,ok,t;};
int main(int c,char**v){vector<R>D;for(int i=1;i<c;i++){FILE*f=fopen(v[i],"rb");R r;while(fread(&r,sizeof r,1,f)==1)D.push_back(r);fclose(f);}
 double T=0,n0=0,s0=0,tf=0;for(auto&r:D)if(r.lev==0&&r.kind==0){T+=r.t;n0++;s0+=r.ok;if(!r.ok)tf+=r.t;}
 printf("nodes %zu, top calls %.0f, success %.3f, nodes per call %.2f, share of time in failed calls %.3f\n",D.size(),n0,s0/n0,D.size()/n0,tf/T);
 auto tab=[&](const char*nm,auto key,int K){vector<array<double,4>>a(K);for(auto&r:D){int k=key(r);if(k<0||k>=K)continue;a[k][0]++;a[k][1]+=r.ok;a[k][2]+=r.t;a[k][3]+=r.tr<0;}printf("%s: bin count P(ok) time(us) share-of-time early-exit\n",nm);for(int k=0;k<K;k++)if(a[k][0]>50)printf(" %3d %8.0f  %.3f  %6.2f  %.3f  %.2f\n",k,a[k][0],a[k][1]/a[k][0],a[k][2]/a[k][0]/1e3,a[k][2]/T,a[k][3]/a[k][0]);};
 tab("level",[](const R&r){return int(r.lev);},14);
 tab("kind 0top 1goon 2best 3backup",[](const R&r){return int(r.kind);},4);
 tab("level0 by room/ext (0.2 steps from -2)",[](const R&r){return r.lev==0&&r.tr>=0?int((r.room+2)/.2):-1;},30);
 tab("level1-3 by room/ext",[](const R&r){return r.lev>=1&&r.lev<=3&&r.tr>=0&&r.kind>=2?int((r.room+2)/.2):-1;},30);
 tab("level4+ by room/ext",[](const R&r){return r.lev>=4&&r.tr>=0&&r.kind>=2?int((r.room+2)/.2):-1;},30);
 tab("level1-3 by weakest link/ext (0.5 steps from -10)",[](const R&r){return r.lev>=1&&r.lev<=3&&r.tr>=0&&r.kind>=2?int((r.low+10)/.5):-1;},30);
 tab("level4+ by weakest link/ext",[](const R&r){return r.lev>=4&&r.tr>=0&&r.kind>=2?int((r.low+10)/.5):-1;},30);
 tab("level1-3 by room+recoverable (room-low)/ext",[](const R&r){return r.lev>=1&&r.lev<=3&&r.tr>=0&&r.kind>=2?int((r.room-r.low+3)/.5):-1;},30);
}
