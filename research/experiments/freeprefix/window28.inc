static void exactWindowDP(State&s,double deadline){
 if(N<=15||elapsed()>=deadline)return;
 vector<vector<int>>C(N+1);
 vector<ll>forcedO(N+1,L0);
 int maxC=0;
 for(int k=0;k<=N;++k){
  for(int v=0;v<N;++v){
   if(hi[v]<k)forcedO[k]+=O[v];
   else if(lo[v]<k&&hi[v]>=k)C[k].push_back(v);
  }
  maxC=max(maxC,(int)C[k].size());
  if(maxC>28)return;
 }
 vector<vector<int>>bitOf(N+1,vector<int>(N,-1));
 for(int k=0;k<=N;++k)for(int b=0;b<(int)C[k].size();++b)bitOf[k][C[k][b]]=b;
 auto solveLinear=[&](double slope,double price)->vector<int>{
  struct St{double val,est;uint32_t mask;int16_t last,par;};
  vector<St>curL,nxtL;
  curL.push_back({0.0,0.0,0u,-1,-1});
  vector<vector<pair<int16_t,int16_t>>>back(N+1);
  constexpr int HSIZE=1<<18,BEAM_W=14000;
  vector<uint64_t>hkey(HSIZE,~0ULL);
  vector<int>hval(HSIZE,-1),touched;
  touched.reserve(32768);
  for(int k=0;k<N;++k){
   if((k&3)==0&&elapsed()>=deadline)return{};
   uint32_t mustBitMask=0;int mustFresh=-1;
   vector<int>elig;
   for(int v=0;v<N;++v)if(lo[v]<=k&&hi[v]>=k){
    elig.push_back(v);
    if(hi[v]==k){if(bitOf[k][v]>=0)mustBitMask|=1u<<bitOf[k][v];else mustFresh=v;}
   }
   int szK=(int)C[k].size(),nextBit[30];
   for(int b=0;b<szK;++b)nextBit[b]=bitOf[k+1][C[k][b]];
   struct EI{int v,ob,nb;uint32_t preq;};
   vector<EI>einf;
   for(int v:elig){
    bool blk=false;uint32_t preq=0;
    for(int u:pred[v]){
     if(hi[u]<k)continue;
     int bu=bitOf[k][u];
     if(bu>=0)preq|=1u<<bu;else{blk=true;break;}
    }
    if(!blk)einf.push_back({v,bitOf[k][v],bitOf[k+1][v],preq});
   }
   nxtL.clear();
   for(int pos:touched){hkey[pos]=~0ULL;hval[pos]=-1;}
   touched.clear();
   for(int si=0;si<(int)curL.size();++si){
    const St&st=curL[si];
    uint32_t missM=mustBitMask&~st.mask;
    int nMiss=__builtin_popcount(missM)+(mustFresh>=0?1:0);
    if(nMiss>1)continue;
    ll ctx=forcedO[k];
    uint32_t mm=st.mask,proj=0;
    while(mm){
     int b=__builtin_ctz(mm);mm&=mm-1;
     ctx+=O[C[k][b]];
     int nb=nextBit[b];if(nb>=0)proj|=1u<<nb;
    }
    for(const auto&ei:einf){
     int v=ei.v;
     if(ei.ob>=0&&((st.mask>>ei.ob)&1u))continue;
     if(nMiss==1){
      if(mustFresh>=0){if(v!=mustFresh)continue;}
      else if(ei.ob<0||!((missM>>ei.ob)&1u))continue;
     }
     if((ei.preq&~st.mask)!=0)continue;
     uint32_t nm=proj|(ei.nb>=0?(1u<<ei.nb):0u);
     double lk=st.last>=0?(slope*sv(st.last,v)-0.002*rv(st.last,v)):0.0;
     double nv=st.val+lk-price*double(ctx*PIN[v]+O[v]*POUT[v])*INV_B;
     uint64_t key=((uint64_t)nm<<10)|(uint64_t)(v+1);
     int h=int((key*0x9e3779b97f4a7c15ULL)>>(64-18));
     while(hkey[h]!=~0ULL&&hkey[h]!=key)h=(h+1)&(HSIZE-1);
     if(hkey[h]==~0ULL){
      if((int)touched.size()>=HSIZE-1024)continue;
      hkey[h]=key;hval[h]=(int)nxtL.size();touched.push_back(h);
      nxtL.push_back({nv,nv,nm,(int16_t)v,(int16_t)si});
     }else{
      int ix=hval[h];
      if(nv>nxtL[ix].val){nxtL[ix].val=nv;nxtL[ix].par=(int16_t)si;}
     }
    }
   }
   if(nxtL.empty())return{};
   if((int)nxtL.size()>BEAM_W){
    // Cost- & link-potential-unbiased beam pruning across distinct C[k+1] subsets!
    int szN=(int)C[k+1].size();
    uint32_t fullN=(szN==32)?~0u:((1u<<szN)-1u);
    ll futP=0;
    for(int v=0;v<N;++v)if(lo[v]>k)futP+=PIN[v];
    double pScale=price*INV_B;
    for(auto&st:nxtL){
     ll nctx=forcedO[k+1],remP=0,remFix=0;
     double remLink=res[st.last];
     uint32_t m1=st.mask;
     while(m1){int b=__builtin_ctz(m1);m1&=m1-1;nctx+=O[C[k+1][b]];}
     uint32_t m0=fullN&~st.mask;
     while(m0){
      int b=__builtin_ctz(m0);m0&=m0-1;
      int u=C[k+1][b];
      remP+=PIN[u];remFix+=O[u]*POUT[u];
      remLink+=res[u]+bid[u];
     }
     st.est=st.val+remLink-pScale*(double(nctx)*(futP+remP)+double(remFix));
    }
    nth_element(nxtL.begin(),nxtL.begin()+BEAM_W,nxtL.end(),[](const St&a,const St&b){return a.est>b.est;});
    nxtL.resize(BEAM_W);
   }
   auto&bk=back[k+1];bk.resize(nxtL.size());
   for(int i=0;i<(int)nxtL.size();++i)bk[i]={nxtL[i].last,nxtL[i].par};
   curL.swap(nxtL);
  }
  if(curL.empty())return{};
  int bi=0;for(int i=1;i<(int)curL.size();++i)if(curL[i].val>curL[bi].val)bi=i;
  vector<int>ord(N);int ci=bi;
  for(int k=N;k>=1;--k){ord[k-1]=back[k][ci].first;ci=back[k][ci].second;}
  return ord;
 };
 double price=1.0;
 for(int it=0;it<5&&elapsed()<deadline;++it){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  double prevBest=BEST_F;
  considerRoute(s,p);
  if(c>B)price=min(1e6,price*2.5+0.5);
  else if(price>1.0)price=max(1.0,0.5*(1.0+price));
  else if(it>=1&&fabs(BEST_F-prevBest)<1e-12)break;
 }
}

