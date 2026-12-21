# 1. Update build_v39c.py (readable solver_v39c.cpp) with 2-buffer curL/nxtL + compact 4B/state back[k]
s = open("research/experiments/v39_fresh/build_v39c.py").read()

old_sl = """ auto solveLinear=[&](double slope,double price)->vector<int>{
  struct St{uint32_t mask;int16_t last;double val,est;int parent;};
  vector<vector<St>>lay(N+1);
  lay[0].push_back({0u,-1,0.0,0.0,-1});
  constexpr int HSIZE=1<<18,BEAM_W=14000;
  vector<uint64_t>hkey(HSIZE,~0ULL);
  vector<int>hval(HSIZE,-1),touched;
  touched.reserve(32768);
  for(int k=0;k<N;++k){
   if((k&3)==0&&elapsed()>=deadline)return{};
   int mustBitMask=0,mustFresh=-1;
   vector<int>elig;
   for(int v=0;v<N;++v)if(lo[v]<=k&&hi[v]>=k){
    elig.push_back(v);
    if(hi[v]==k){if(bitOf[k][v]>=0)mustBitMask|=1<<bitOf[k][v];else mustFresh=v;}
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
   auto&curL=lay[k];auto&nxtL=lay[k+1];
   for(int pos:touched){hkey[pos]=~0ULL;hval[pos]=-1;}
   touched.clear();
   for(int si=0;si<(int)curL.size();++si){
    const St&st=curL[si];
    uint32_t missM=(uint32_t)mustBitMask&~st.mask;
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
      nxtL.push_back({nm,(int16_t)v,nv,nv,si});
     }else{
      int ix=hval[h];
      if(nv>nxtL[ix].val){nxtL[ix].val=nv;nxtL[ix].parent=si;}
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
  }
  auto&fin=lay[N];if(fin.empty())return{};
  int bi=0;for(int i=1;i<(int)fin.size();++i)if(fin[i].val>fin[bi].val)bi=i;
  vector<int>ord(N);int ci=bi;
  for(int k=N;k>=1;--k){ord[k-1]=lay[k][ci].last;ci=lay[k][ci].parent;}
  return ord;
 };"""

new_sl = """ auto solveLinear=[&](double slope,double price)->vector<int>{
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
 };"""

assert old_sl in s
s = s.replace(old_sl, new_sl, 1)
open("research/experiments/v39_fresh/build_v39c.py", "w").write(s)

# 2. Update pack_v39c.py identically!
p = open("research/experiments/v39_fresh/pack_v39c.py").read()
old_p = """    "auto sL=[&](Za sl,Za pr)->Zg<Zc>{"
    "Yp St{uint32_t m;int16_t l;Za v,e;Zc p;};Zg<Zg<St>>ly(N+1);ly[0].push_back({0u,-1,0.0,0.0,-1});"
    "constexpr Zc HS=1<<18,BW=14000;Zg<uint64_t>hk(HS,~0ULL);Zg<Zc>hv(HS,-1),tc;tc.reserve(32768);"
    "Zb k=0;k<N;++k){if((k&3)==0&&elapsed()>=dl)Zd{};Zc mBM=0,mF=-1;Zg<Zc>el;"
    "Zb v=0;v<N;++v)if(lo[v]<=k&&hi[v]>=k){el.push_back(v);if(hi[v]==k){if(bO[k][v]>=0)mBM|=1<<bO[k][v];else mF=v;}}"
    "Zc sz=(Zc)C[k].size(),nB[30];Zb b=0;b<sz;++b)nB[b]=bO[k+1][C[k][b]];"
    "Yp EI{Zc v,o,n;uint32_t q;};Zg<EI>ei;"
    "for(Zc v:el){bool bk=false;uint32_t pq=0;for(Zc u:pred[v]){if(hi[u]<k)continue;Zc bu=bO[k][u];if(bu>=0)pq|=1u<<bu;else{bk=true;break;}}if(!bk)ei.push_back({v,bO[k][v],bO[k+1][v],pq});}"
    "auto&cL=ly[k];auto&nL=ly[k+1];for(Zc p:tc){hk[p]=~0ULL;hv[p]=-1;}tc.clear();"
    "Zb si=0;si<(Zc)cL.size();++si){Zf St&st=cL[si];uint32_t mM=(uint32_t)mBM&~st.m;"
    "Zc nM=__builtin_popcount(mM)+(mF>=0?1:0);if(nM>1)continue;ll cx=fO[k];uint32_t mm=st.m,pj=0;"
    "while(mm){Zc b=__builtin_ctz(mm);mm&=mm-1;cx+=O[C[k][b]];Zc nb=nB[b];if(nb>=0)pj|=1u<<nb;}"
    "for(Zf auto&e:ei){Zc v=e.v;if(e.o>=0&&((st.m>>e.o)&1u))continue;"
    "if(nM==1){if(mF>=0){if(v!=mF)continue;}else if(e.o<0||!((mM>>e.o)&1u))continue;}"
    "if((e.q&~st.m)!=0)continue;uint32_t nm=pj|(e.n>=0?(1u<<e.n):0u);"
    "Za lk=st.l>=0?(sl*sv(st.l,v)-0.002*rv(st.l,v)):0.0,nv=st.v+lk-pr*Za(cx*PIN[v]+O[v]*POUT[v])*INV_B;"
    "uint64_t ky=((uint64_t)nm<<10)|(uint64_t)(v+1);Zc h=Zc((ky*0x9e3779b97f4a7c15ULL)>>(64-18));"
    "while(hk[h]!=~0ULL&&hk[h]!=ky)h=(h+1)&(HS-1);"
    "if(hk[h]==~0ULL){if((Zc)tc.size()>=HS-1024)continue;hk[h]=ky;hv[h]=(Zc)nL.size();tc.push_back(h);nL.push_back({nm,(int16_t)v,nv,nv,si});}"
    "else{Zc ix=hv[h];if(nv>nL[ix].v){nL[ix].v=nv;nL[ix].p=si;}}}}"
    "if(nL.empty())Zd{};"
    "if((Zc)nL.size()>BW){Zc sN=(Zc)C[k+1].size();uint32_t fN=(sN==32)?~0u:((1u<<sN)-1u);ll fP=0;"
    "Zb v=0;v<N;++v)if(lo[v]>k)fP+=PIN[v];Za pS=pr*INV_B;"
    "for(auto&st:nL){ll nc=fO[k+1],rP=0,rF=0;Za rL=res[st.l];uint32_t m1=st.m;"
    "while(m1){Zc b=__builtin_ctz(m1);m1&=m1-1;nc+=O[C[k+1][b]];}"
    "uint32_t m0=fN&~st.m;while(m0){Zc b=__builtin_ctz(m0);m0&=m0-1;Zc u=C[k+1][b];rP+=PIN[u];rF+=O[u]*POUT[u];rL+=res[u]+bid[u];}"
    "st.e=st.v+rL-pS*(Za(nc)*(fP+rP)+Za(rF));}"
    "nth_element(nL.begin(),nL.begin()+BW,nL.end(),[](Zf St&a,Zf St&b){Zd a.e>b.e;});nL.resize(BW);}}"
    "auto&fn=ly[N];if(fn.empty())Zd{};Zc bi=0;Zb i=1;i<(Zc)fn.size();++i)if(fn[i].v>fn[bi].v)bi=i;"
    "Zg<Zc>od(N);Zc ci=bi;Zb k=N;k>=1;--k){od[k-1]=ly[k][ci].l;ci=ly[k][ci].p;}Zd od;};\""""

new_p = """    "auto sL=[&](Za sl,Za pr)->Zg<Zc>{"
    "Yp St{Za v,e;uint32_t m;int16_t l,p;};Zg<St>cL,nL;cL.push_back({0.0,0.0,0u,-1,-1});"
    "Zg<Zg<pair<int16_t,int16_t>>>bk(N+1);"
    "constexpr Zc HS=1<<18,BW=14000;Zg<uint64_t>hk(HS,~0ULL);Zg<Zc>hv(HS,-1),tc;tc.reserve(32768);"
    "Zb k=0;k<N;++k){if((k&3)==0&&elapsed()>=dl)Zd{};uint32_t mBM=0;Zc mF=-1;Zg<Zc>el;"
    "Zb v=0;v<N;++v)if(lo[v]<=k&&hi[v]>=k){el.push_back(v);if(hi[v]==k){if(bO[k][v]>=0)mBM|=1u<<bO[k][v];else mF=v;}}"
    "Zc sz=(Zc)C[k].size(),nB[30];Zb b=0;b<sz;++b)nB[b]=bO[k+1][C[k][b]];"
    "Yp EI{Zc v,o,n;uint32_t q;};Zg<EI>ei;"
    "for(Zc v:el){bool fl=false;uint32_t pq=0;for(Zc u:pred[v]){if(hi[u]<k)continue;Zc bu=bO[k][u];if(bu>=0)pq|=1u<<bu;else{fl=true;break;}}if(!fl)ei.push_back({v,bO[k][v],bO[k+1][v],pq});}"
    "nL.clear();for(Zc p:tc){hk[p]=~0ULL;hv[p]=-1;}tc.clear();"
    "Zb si=0;si<(Zc)cL.size();++si){Zf St&st=cL[si];uint32_t mM=mBM&~st.m;"
    "Zc nM=__builtin_popcount(mM)+(mF>=0?1:0);if(nM>1)continue;ll cx=fO[k];uint32_t mm=st.m,pj=0;"
    "while(mm){Zc b=__builtin_ctz(mm);mm&=mm-1;cx+=O[C[k][b]];Zc nb=nB[b];if(nb>=0)pj|=1u<<nb;}"
    "for(Zf auto&e:ei){Zc v=e.v;if(e.o>=0&&((st.m>>e.o)&1u))continue;"
    "if(nM==1){if(mF>=0){if(v!=mF)continue;}else if(e.o<0||!((mM>>e.o)&1u))continue;}"
    "if((e.q&~st.m)!=0)continue;uint32_t nm=pj|(e.n>=0?(1u<<e.n):0u);"
    "Za lk=st.l>=0?(sl*sv(st.l,v)-0.002*rv(st.l,v)):0.0,nv=st.v+lk-pr*Za(cx*PIN[v]+O[v]*POUT[v])*INV_B;"
    "uint64_t ky=((uint64_t)nm<<10)|(uint64_t)(v+1);Zc h=Zc((ky*0x9e3779b97f4a7c15ULL)>>(64-18));"
    "while(hk[h]!=~0ULL&&hk[h]!=ky)h=(h+1)&(HS-1);"
    "if(hk[h]==~0ULL){if((Zc)tc.size()>=HS-1024)continue;hk[h]=ky;hv[h]=(Zc)nL.size();tc.push_back(h);nL.push_back({nv,nv,nm,(int16_t)v,(int16_t)si});}"
    "else{Zc ix=hv[h];if(nv>nL[ix].v){nL[ix].v=nv;nL[ix].p=(int16_t)si;}}}}"
    "if(nL.empty())Zd{};"
    "if((Zc)nL.size()>BW){Zc sN=(Zc)C[k+1].size();uint32_t fN=(sN==32)?~0u:((1u<<sN)-1u);ll fP=0;"
    "Zb v=0;v<N;++v)if(lo[v]>k)fP+=PIN[v];Za pS=pr*INV_B;"
    "for(auto&st:nL){ll nc=fO[k+1],rP=0,rF=0;Za rL=res[st.l];uint32_t m1=st.m;"
    "while(m1){Zc b=__builtin_ctz(m1);m1&=m1-1;nc+=O[C[k+1][b]];}"
    "uint32_t m0=fN&~st.m;while(m0){Zc b=__builtin_ctz(m0);m0&=m0-1;Zc u=C[k+1][b];rP+=PIN[u];rF+=O[u]*POUT[u];rL+=res[u]+bid[u];}"
    "st.e=st.v+rL-pS*(Za(nc)*(fP+rP)+Za(rF));}"
    "nth_element(nL.begin(),nL.begin()+BW,nL.end(),[](Zf St&a,Zf St&b){Zd a.e>b.e;});nL.resize(BW);}"
    "auto&bL=bk[k+1];bL.resize(nL.size());Zb i=0;i<(Zc)nL.size();++i)bL[i]={nL[i].l,nL[i].p};cL.swap(nL);}"
    "if(cL.empty())Zd{};Zc bi=0;Zb i=1;i<(Zc)cL.size();++i)if(cL[i].v>cL[bi].v)bi=i;"
    "Zg<Zc>od(N);Zc ci=bi;Zb k=N;k>=1;--k){od[k-1]=bk[k][ci].first;ci=bk[k][ci].second;}Zd od;};\""""

assert old_p in p
p = p.replace(old_p, new_p, 1)
open("research/experiments/v39_fresh/pack_v39c.py", "w").write(p)
print("Updated build_v39c.py and pack_v39c.py OK!")
