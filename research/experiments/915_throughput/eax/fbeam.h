// Beam over prefixes scored by the priced path model. States keep only the visited bits of agents whose window is open (by slot).
struct Beam{
 typedef Guide::Z Z;typedef int I8 __attribute__((vector_size(32)));typedef unsigned long long U;
 static constexpr int WM=8;
 template<int WN>struct St{U b[WN];float v,sc;int tok,price;unsigned h;int last;};
 alignas(32) float T8[256][8],LS[512][512],nt[512],Oc[512],ln[512],wt[512];
 vector<vector<unsigned>> hist;vector<float> cs;vector<unsigned> cp;vector<unsigned short> cj;vector<unsigned> tab;
 unsigned zob[505];vector<float> logbe,yv;
 double occ=1;float eps=1e-4;int hor=8;ll made=0,tried=0,dups=0;double best=-1,bestG=0;vector<int> route,freeRoute;double freeBest=-1;
 int resolveEvery=40,RR=1,RS=5;double RT=3,soft=1,damp=.6;
 void init(){for(int m=0;m<256;m++)for(int i=0;i<8;i++)T8[m][i]=m>>i&1?-1e30f:0;U x=88172645463325252ull;for(int j=0;j<N;j++){x^=x<<13;x^=x>>7;x^=x<<17;zob[j]=x>>32;}}
 static inline int mask8(I8 c){
#ifdef __AVX2__
  return __builtin_ia32_movmskps256((__attribute__((vector_size(32))) float)c);
#else
  int m=0;for(int i=0;i<8;i++)m|=(c[i]&1)<<i;return m;
#endif
 }
 vector<vector<float>> ly_,ln_;
 void occupancy(const Guide&G,int from){ // logs of the chance that an agent is still to come / already done, from position k on
  for(int j=0;j<N;j++){float y=0;for(int k=N;k>=from;k--){if(k<N&&k<=hi[j]&&k>=lo[j])y+=G.at(k,j);float q=min(1.f,max(0.f,y));ly_[k][j]=occ*logf(max(q,eps));ln_[k][j]=occ*logf(max(1-q,eps));}}}
 template<int WN>void run(Guide&G,int W,const vector<vector<float>>&lw){ // lw: beta*(link value-1)
  ly_.resize(N+1,vector<float>(N));ln_.resize(N+1,vector<float>(N));occupancy(G,0);
  const int K=G.K,n=K/8;const double cc=G.beta*INV_B/G.unit*G.mu;hist.assign(N,{});
  static vector<St<WN>> cur,nx;cur.assign(1,St<WN>{});nx.clear();cur[0].last=-1;double price=0;for(int j=0;j<N;j++)price+=PIN[j];cur[0].price=price;
  int ag[512],ca[512];fill_n(ag,512,-1);fill_n(ca,512,-1);double dupf=.3,pbar=price;
  vector<array<U,WN>> pm(N);array<U,WN> H,HM[24];int hc[24];
  for(int k=0;k<N;k++){
   for(int j:G.out[k])if(ag[G.slot[j]]==j)ag[G.slot[j]]=-1;
   for(int j:G.in[k])ag[G.slot[j]]=j;
   // link table from the agents of the last position to those of this one
   for(int j:G.in[k]){int r=G.slot[j];for(int c=0;c<K;c++)if(ca[c]>=0)LS[c][r]=lw[ca[c]][j];}
   H.fill(0);for(int j=0;j<0;j++);for(int j:G.out[k+1])H[G.slot[j]>>6]|=1ull<<(G.slot[j]&63);
   const int hz=min(hor,N-1-k);for(int d=0;d<hz;d++){HM[d].fill(0);hc[d]=d+2;}
   for(int r=0;r<K;r++)if(int j=ag[r];j>=0){for(int d=max(0,hi[j]-k-1);d<hz;d++)HM[d][r>>6]|=1ull<<(r&63);}
   for(int d=0;d<hz;d++)for(int e=1;e<=d+1&&k+e<N;e++)for(int j:G.in[k+e])if(hi[j]<=k+1+d)hc[d]--;
   bool pc[512];const double Ts=G.T[k+1];double pb=0;{int c=0;for(size_t q=0;q<cur.size();q+=1+cur.size()/64)pb+=cur[q].price,c++;pb/=c;}pbar=pb;
   float open=0;for(int r=0;r<K;r++){int j=ag[r];if(j<0){nt[r]=-1e30f;Oc[r]=ln[r]=wt[r]=0;pc[r]=false;continue;}
    wt[r]=ly_[k+1][j]-G.beta*(G.lam[j]+G.cen[j]);ln[r]=ln_[k+1][j];open+=wt[r];Oc[r]=cc*O[j];
    nt[r]=logf(G.be[k][r]+1e-30f)-wt[r]+ln[r]-cc*(PIN[j]*Ts-double(O[j])*PIN[j]+O[j]*pbar);
    pm[j].fill(0);pc[r]=false;for(int p:pred_[j])if(hi[p]>=k&&lo[p]<k){pm[j][G.slot[p]>>6]|=1ull<<(G.slot[p]&63);pc[r]=true;}else if(hi[p]>=k&&lo[p]>=k)nt[r]=-1e30f;}
   // sum of the done-minus-open terms, by byte
   static float bt[64][256];for(int g=0;g<n;g++){bt[g][0]=0;for(int m=1;m<256;m++){int l=__builtin_ctz(m);bt[g][m]=bt[g][m&(m-1)]+(ag[g*8+l]<0?0:ln[g*8+l]-wt[g*8+l]);}}
   alignas(32) float buf[512];
   auto scan=[&](int from,int step,float tau){cs.clear();cp.clear();cj.clear();const Z tz=Z{}+tau;
    for(size_t q=from;q<cur.size();q+=step){const St<WN>&s=cur[q];tried++;
     int must=-1,cnt=0;for(int w=0;w<WN;w++){U m=H[w]&~s.b[w];if(m){cnt+=__builtin_popcountll(m);must=w*64+__builtin_ctzll(m);}}if(cnt>1)continue;
     bool bad=false;for(int d=0;d<hz;d++){int t=0;for(int w=0;w<WN;w++)t+=__builtin_popcountll(HM[d][w]&~s.b[w]);bad|=t>hc[d];}if(bad)continue;
     const unsigned char*by=(const unsigned char*)s.b;float sh=s.v+open;for(int g=0;g<n;g++)sh+=bt[g][by[g]];
     sh-=cc*(s.tok-Ts)*s.price;const Z bz=Z{}+sh,pz=Z{}+float(s.price-pbar);U hit[WN]={};
     const Z*L=s.last<0?nullptr:(const Z*)LS[s.last],*nz=(const Z*)nt,*oz=(const Z*)Oc;Z*o=(Z*)buf;
     for(int g=0;g<n;g++){Z x=nz[g]-pz*oz[g]+*(const Z*)T8[by[g]];if(L)x+=L[g];x+=bz;o[g]=x;hit[g>>3]|=U(mask8(x>tz))<<((g&7)*8);}
     for(int w=0;w<WN;w++)for(U m=hit[w];m;m&=m-1){int r=w*64+__builtin_ctzll(m);if(must>=0&&r!=must)continue;
      if(pc[r]){const auto&p=pm[ag[r]];U z=0;for(int e=0;e<WN;e++)z|=p[e]&~s.b[e];if(z)continue;}
      cs.push_back(buf[r]);cp.push_back(q);cj.push_back(r);}}};
   float tau=-1e20f;const double want=W/(1-dupf);
   if(cur.size()*20>want){int step=max<int>(1,cur.size()/(want<4000?64:200));scan(step/2,step,-1e20f);size_t rk=min<double>(cs.size()-1.,want/step);if(!cs.empty()&&rk+1<cs.size()){nth_element(cs.begin(),cs.begin()+rk,cs.end(),greater<float>());tau=cs[rk];}}
   scan(0,1,tau);
   if(cs.empty()){if(tau>-1e19f)scan(0,1,-1e20f);if(cs.empty()){best=-1;return;}}
   if(cs.size()>want*1.5+64){static vector<float> t;t=cs;size_t rk=want;nth_element(t.begin(),t.begin()+rk,t.end(),greater<float>());tau=t[rk];}
   // children, one per (visited set, last agent)
   size_t sz=64;while(sz<cs.size()*2)sz*=2;tab.assign(sz,0);nx.clear();auto&hs=hist[k];hs.clear();double voff=0;{size_t b=max_element(cs.begin(),cs.end())-cs.begin();voff=cc*double(PIN[ag[cj[b]]])*cur[cp[b]].tok;}
   int cand=0;for(size_t c=0;c<cs.size();c++){if(cs[c]<tau)continue;cand++;const St<WN>&s=cur[cp[c]];const int r=cj[c],j=ag[r];unsigned h=s.h^zob[j];unsigned key=(h^(zob[j]*0x9E3779B1u));size_t x=(key*0x9E3779B1u)&(sz-1);
     float v=float(s.v+(s.last<0?0.:double(LS[s.last][r]))-cc*double(PIN[j])*s.tok+voff);int at=-1;
     for(;tab[x];x=(x+1)&(sz-1)){auto&y=nx[tab[x]-1];if(y.h==h&&y.last==r){at=tab[x]-1;break;}}
     if(at>=0){dups++;if(v>nx[at].v)nx[at].v=v,nx[at].sc=cs[c],hs[at]=cp[c]<<9|j;continue;}
     St<WN> t=s;t.b[r>>6]|=1ull<<(r&63);for(int w=0;w<WN;w++)t.b[w]&=~H[w];t.v=v;t.sc=cs[c];t.tok+=O[j];t.price-=PIN[j];t.h=h;t.last=r;nx.push_back(t);hs.push_back(cp[c]<<9|j);tab[x]=nx.size();}
   made+=nx.size();dupf=.7*dupf+.3*min(.8,1-double(nx.size())/max(1,cand));
   // keep values small
   float m=nx[0].v;for(auto&s:nx)m=max(m,s.v);for(auto&s:nx)s.v-=m;
   cur.swap(nx);
   for(int j:G.out[k])if(ca[G.slot[j]]==j)ca[G.slot[j]]=-1;
   for(int j:G.in[k]){int c=G.slot[j];ca[c]=j;for(int r=0;r<K;r++)if(ag[r]>=0)LS[c][r]=lw[j][ag[r]];}
   if(resolveEvery&&k+2<N&&(k+1)%resolveEvery==0){ // re-price the rest of the route for the present beam
    float top=-1e30f;for(auto&s:cur)top=max(top,s.sc);double tot=0;static float vis[512];memset(vis,0,sizeof vis);memset(G.start_,0,sizeof G.start_);G.t0=0;
    for(auto&s:cur){double w=soft*(s.sc-top);if(w<-12)continue;w=exp(w);tot+=w;G.start_[s.last]+=w;G.t0+=w*s.tok;for(int e=0;e<WN;e++)for(U b=s.b[e];b;b&=b-1)vis[e*64+__builtin_ctzll(b)]+=w;}
    for(int r=0;r<K;r++)G.start_[r]/=tot;G.t0/=tot;fill_n(G.want,N,1.);for(int j=0;j<N;j++)if(hi[j]<=k)G.want[j]=0;else if(lo[j]<=k)G.want[j]=max(0.,1-vis[G.slot[j]]/tot);
    G.k0=k;G.nh=0;double dt=G.t0-G.T[k+1];for(int m=k+1;m<=N;m++)G.T[m]+=dt*double(N-m)/(N-k-1.);
    G.sweep(RR,RS,RT,damp);occupancy(G,k+1);
   }
  }
  // exact score of the most promising final states
  vector<int> id(cur.size());iota(id.begin(),id.end(),0);int kp=min<int>(id.size(),60);partial_sort(id.begin(),id.begin()+kp,id.end(),[&](int a,int b){return cur[a].v>cur[b].v;});best=freeBest=-1;
  for(int q=0;q<kp;q++){vector<int> r(N);unsigned c=id[q];for(int k=N;k--;){unsigned x=hist[k][c];r[k]=x&511;c=x>>9;}
   double g=0,e=0,t=L0,co=extra;for(int k=0;k<N;k++){if(k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*PIN[r[k]];t+=O[r[k]];}
   double f=(QQ*.001+g)/(QQ*.001+100.*(N-1))*100*exp(-co*INV_B-.002*e);if(f>freeBest)freeBest=f,freeRoute=r,bestG=g;if(co<=Bud&&f>best)best=f,route=r;}
 }
 void go(Guide&G,int W,const vector<vector<float>>&lw){if(G.K<=128)run<2>(G,W,lw);else if(G.K<=256)run<4>(G,W,lw);else run<8>(G,W,lw);}
};
