#define main contest_main
#include <cassert>
#include "depth.inc"
static int attemptedLevel[testDepth+1],acceptedLevel[testDepth+1];
#include "instrumented_b.inc"
#undef main
#include <cassert>
#include <random>
int main(){
 T_START=chrono::steady_clock::now();
 RNG g(280293);
 int nHole=0,noHole=0,longH=0;
 int repairs=0,legalRepairs=0,barriers=0,through=0;
 int geometric=0;
 int paired=0,denied=0;
 int lifted=0,scanned=0;int checks[4]={},ok[4]={},cases=0,nc=0;
 for(int run=0;run<510;run++){
  N=run<400?3+g.range(7):50+g.range(451);
  B=1000000000000000LL;INV_B=1.0/B;Qsum=N*50;U=Qsum+100.*(N-1);
  L0=g.range(200000)+1;QG_EST=U;
  O.resize(N);PIN.resize(N);POUT.resize(N);lo.resize(N);hi.resize(N);
  succ.assign(N,{});pred.assign(N,{});SR.resize(N*N);
  for(int i=0;i<N;i++){
   O[i]=g.range(50001);PIN[i]=1+g.range(10000);POUT[i]=g.range(10000)+1;
   lo[i]=g.range(i+1);hi[i]=i+g.range(N-i);
   if(run%2==0)lo[i]=0,hi[i]=N-1;
   for(int j=0;j<N;j++)SR[i*N+j]=(run<400?0:g.range(100001))|(g.range(1001)<<17);
  }
  if(run%3!=0)for(int j=0;j<N;j++)for(int i=0;i<j;i++)if(g.range(N)<(run%3==1?1:5)){
   succ[i].push_back(j);pred[j].push_back(i);
  }
  vector<int>p(N);iota(p.begin(),p.end(),0);State a;a.init(p);
  BEST=a;BEST_F=a.F();
  if(run<400){
   // Exhaustively verify the determinant and the open-path sentinel.
   // Under transposition, reverse X,Y and swap both resource coordinates.
   for(int i=0;i<N;i++)for(int j=i+1;j<N;j++)for(int k=j+1;k<=N;k++){
    Move m{0,i,j,k-1};deltaBlock(a,m);
    auto q=p;rotate(q.begin()+i,q.begin()+j,q.begin()+k);
    ll f=fullCost(q)-a.cost;
    assert(f==m.dC);
    int c[3]={i,j,k};ll dc=0;
    for(int z=0;z<3;z++){
     int x=c[z],y=c[(z+1)%3];
     dc+=(a.PP[x]+3971)*(a.PO[y]-21251)-(a.PO[x]-21251)*(a.PP[y]+3971);
    }
    assert(dc==f);
    auto mirrored=[&](const vector<int>&o){
     ll z=0,tok=0;
     for(auto it=o.rbegin();it!=o.rend();it++){z+=tok*O[*it];tok+=PIN[*it];}
     return z;
    };
    assert(mirrored(q)-mirrored(p)==f);
    auto prices=[&](const vector<int>&o){
     ll t=0;
     for(int v=0;v<=N;v++){
      int x=(!v?N:o[v-1]),y=v==N?N:o[v];
      t+=(x+2)*515-(y+4)*2701;
     }
     return t;
    };
    assert(prices(q)==prices(p));
    // Compare the crossing interval with direct reconstruction.
    State mid=a;applyMove(mid,m);
    int xMin=N,xMax=-1,yMin=N,yMax=-1;
    for(int u=0;u<N;u++)for(int v:succ[u])if(mid.pos[u]>mid.pos[v]){
     xMin=min(xMin,mid.pos[u]);xMax=max(xMax,mid.pos[u]);
     yMin=min(yMin,mid.pos[v]);yMax=max(yMax,mid.pos[v]);
    }
    if(xMax>=0)for(int x=0;x<N;x++)for(int y=x+1;y<N;y++)for(int z=y+1;z<=N;z++){
     Move h{0,x,y,z-1};
     bool predicted=x<=yMin&&yMin<=yMax&&yMax<y&&y<=xMin&&xMax<z&&precedenceBlock(mid,h);
     auto r=mid.p;rotate(r.begin()+x,r.begin()+y,r.begin()+z);
     int pos[10];for(int n=0;n<N;n++)pos[r[n]]=n;
     bool ok=true;for(int u=0;u<N;u++)for(int v:succ[u])if(pos[u]>=pos[v])ok=false;
     assert(predicted==ok);repairs++;legalRepairs+=ok;
    }
    ++geometric;
   }
   // Constant G makes the linearized cost and risk oracle exact.
   auto q=p;for(int r=0;r<4*N;r++){int i=g.range(N),j=g.range(N); swap(q[i],q[j]);if(!validOrder(q))swap(q[i],q[j]);}State t;t.init(q);assert(validOrder(t.p));
   propagateWindows();slotPrices();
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
   if(N<=7){
    auto isTree=[&](auto&&self,int i,int j,const vector<int>&v)->bool{
     if(j-i<=1)return true;
     int mn=N,mx=-1;
     for(int k=i;k<j;k++)mn=min(mn,v[k]),mx=max(mx,v[k]);
     if(mx-mn+1!=j-i)return false;
     for(int k=i+1;k<j;k++)if(self(self,i,k,v)&&self(self,k,j,v))return true;
     return false;
    };
    vector<int>v=p;double opt=a.F();
    do { if(validOrder(v)&&isTree(isTree,0,N,v))opt=max(opt,scoreF(v)); }while(next_permutation(v.begin(),v.end()));
    for(int skip:{1,2,4}){
     State z=a;chart(z,g,N,2,skip,1e8,1.);
     assert(validOrder(z.p)&&isTree(isTree,0,N,z.p)&&abs(z.F()-scoreF(z.p))<1e-11);
     assert(z.F()>=a.F()-1e-10&&z.F()<=opt+1e-10);
     if(N==3&&skip==1)assert(abs(z.F()-opt)<1e-10);
     nc++;
    }
   }
  }else{
   propagateWindows();slotPrices();toll=.15;edgePrices(1./U);makeCandidates();initQ(12);
   conf=1.5;rare=10;activeP=2;prior=.06;rent=.05;updateCoalitions(a,g);
   scan=2;term=.6;edgeScale=INV_B*1e6;multiK=4;nShift=6;rough=run&1;fill_n(coins,4096,100.);
   for(int i=0;i<N;i++){rerank(a,i);fillQ(i,12);pairCuts(a,i);}
   maxBlock=4;extendC=6;lenG=7;keepG=5;therm=1.18;baseNoise=1;
   for(auto &v:shock)v=-log(-log((g.range(1048576)+.5)/1048576.));
#include "configure.inc"
   prepareIncoming();extension=.00075;
   // Rebuild everything independently after both accepted and rejected paths.
   {
    State route=a;WindowPenalty wh;
    fill_n(wh.multiplier,N,4);wh.init(route);
    RNG hr(run*12349+73);
    for(int i=0;i<600;i++){
     int at=hr.range(N);
     double grant=i%7?scal*.3:scal*4;
     State before=route;
     ll save=B;
     if(i%4==0)B=route.cost;
     INV_B=1./B;
     bool ok=hole(route,wh,at,grant,1.);
     if(ok){
      ++nHole;assert(validOrder(route.p)&&route.cost<=B);
      assert(route.F()+grant>=before.F()-1.e-10);
      State r;r.init(route.p);
      assert(route.Gi==r.Gi&&route.Ei==r.Ei&&route.cost==r.cost);
      assert(route.pos==r.pos&&route.PP==r.PP&&route.PO==r.PO);
      int changes=0;
      for(int j=0;j<N;j++){
       assert(wh.D[j]==0&&wh.weight[j]==4&&wh.LOK[j]==lo[route.p[j]]&&wh.HIK[j]==hi[route.p[j]]);
       changes+=before.p[j]!=route.p[j];
      }
      assert(changes>=2);longH+=changes>=3;
     }else{
      ++noHole;assert(route.p==before.p&&route.pos==before.pos&&route.PO==before.PO&&route.PP==before.PP);
      assert(route.Gi==before.Gi&&route.Ei==before.Ei&&route.cost==before.cost);
     }
     B=save;INV_B=1./B;
    }
   }
   State tracked=a;
   WindowPenalty tw;fill_n(tw.multiplier,N,4);tw.init(tracked);
   tw.freeAll=true;
   for(int i=0;i<N;i++)if(lo[i]||hi[i]!=N-1)tw.freeAll=false;
   RNG pr(12345+run);
   for(int it=0;it<2000;it++){
    tick=1+timeoutR+run*128+it/16;
    Move attempt;
    if(quick(tracked,pr,attempt)){
     State before=tracked;
     int pen=tw.total;
     // Include deliberately large deficits to exercise deep unwind and closure.
     double scale=0.002+100*tracked.invQG;
     extension=it%3==0?scale*12:.00075;
     double room=it%3==0?-scale*(.2+.02*pr.range(270)):(it%8==0?-0.000005:-0.00022);
     ll originalBudget=B;
     B=it%5?originalBudget:tracked.cost+max(0LL,attempt.dC);
     INV_B=1./B;
     bool barrier=!precedenceBlock(tracked,attempt);barriers+=barrier;
     bool accepted=!barrier&&chainStep(tracked,tw,attempt,room,1.,1e-6,testDepth);
     if(!accepted){
      ++denied;assert(tracked.p==before.p&&tw.total==pen);
     }else{
      ++paired;through+=barrier;
      applyMove(before,attempt);
      assert(tracked.F()-before.F()+room-1e-6*(tw.total-pen)>-1e-8);
     }
     State rebuilt;rebuilt.init(tracked.p);
     assert(tracked.pos==rebuilt.pos&&tracked.PO==rebuilt.PO&&tracked.PP==rebuilt.PP);
     assert(tracked.Gi==rebuilt.Gi&&tracked.Ei==rebuilt.Ei&&tracked.cost==rebuilt.cost&&tracked.cost<=B);
     B=originalBudget;INV_B=1./B;
     int violations=0;
     for(int j=0;j<N;j++){
      int u=tracked.p[j],d=tw.distance(u,j);
      assert(d<=8&&tracked.pos[u]==j&&tw.D[j]==tw.multiplier[u]*d);
      violations+=tw.multiplier[u]*d;
      for(int v:succ[u])assert(j<tracked.pos[v]);
      if(tw.total)assert(tw.prefix[j+1]==violations);
     }
     assert(tw.total==violations);
     if(it%57==0)tw.adjust(tracked);
    }
    int k=it%4;Move m;double carry=-1;
    if(!(k==0?quick(a,g,m):k==1?four(a,g,m,4,6):k==2?fan(a,g,m,1.,1.,10.,carry):braid(a,g,m,4,6)))continue;
    State z=a;applyMove(z,m);State rebuild;rebuild.init(z.p);
    assert(z.cost==rebuild.cost&&z.Gi==rebuild.Gi&&z.Ei==rebuild.Ei);
    assert(z.PO==rebuild.PO&&z.PP==rebuild.PP&&z.pos==rebuild.pos);
    assert(feasibleMove(a,m)==validOrder(z.p));
    WindowPenalty wp;fill_n(wp.multiplier,N,4);wp.init(a);
    bool prec=true;int wd=0,md=0;
    for(int i=0;i<N;i++){
     int w=wp.distance(z.p[i],i);wd+=4*w;md=max(md,w);
     for(int j:succ[i])prec&=z.pos[i]<z.pos[j];
    }
    auto reject=[](int x){return false;};int diff=wp.delta(a,m,0,reject);
    assert((md>8?wp.forbidden:wd)==diff);
    assert(prec==(k%2?fourPrec(a,m):precedenceBlock(a,m)));
    if(k==0){
     State o=a;
     if(lift(o,m,wp,100.,1.,1.,g)){
      State full;full.init(o.p);assert(o.p==full.p&&o.pos==full.pos&&o.PP==full.PP&&o.PO==full.PO);
      assert(o.Gi==full.Gi&&o.Ei==full.Ei&&o.cost==full.cost);
      int d=0;
      for(int i=0;i<N;i++){
       d+=wp.distance(o.p[i],i)*4;
       for(int v:succ[o.p[i]])assert(o.pos[v]>i);
      }
      assert(d==wp.total);lifted++;
     }
     Move m2;
     if(heatBath(a,g,m2,500.,1.,.0,carry)){
      State q=a;applyMove(q,m2);State full;full.init(q.p);
      assert(q.pos==full.pos&&q.Gi==full.Gi&&q.Ei==full.Ei&&q.cost==full.cost&&precedenceBlock(a,m2));scanned++;
     }
    }
    checks[k]++;if(validOrder(z.p)){ok[k]++;a=z;}
   }
  }
 }
 printf("conflict tests %d feasible %d, attempts %d repaired %d\n",repairs,legalRepairs,barriers,through);
 printf("hole accept %d reject %d long %d\n",nHole,noHole,longH);assert(nHole&&noHole&&longH);
 printf("geometry %d\n",geometric);
 printf("paired %d, rejected %d\n",paired,denied);
 assert(paired&&denied);
 for(int t=0;t<=testDepth;t++)printf("level %d entries %d accepts %d\n",t,attemptedLevel[t],acceptedLevel[t]);
 assert(attemptedLevel[testDepth]&&acceptedLevel[testDepth]);
 printf("lifted %d, gap checks %d\n",lifted,scanned);
 printf("%d small DP comparisons and %d nested rearrangement checks\n",cases,nc);
 for(int k=0;k<4;k++)printf("type %d checked %d (%d feasible)\n",k,checks[k],ok[k]);
}
