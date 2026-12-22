#ifndef LAP
#define LAP(i)
#endif
// Beam over prefixes, scored by the priced path model. Candidates come from lists sorted per last agent.
struct Beam{
 template<int WN>struct St{U b[WN];float v,tok,price;int last;};
 static constexpr float NO=-1e30f;
 FI int sign8(I8 c){
#ifdef __AVX2__
  return __builtin_ia32_movmskps256((Z)c);
#else
  int m=0;for(int i=0;i<8;i++)m|=int(unsigned(c[i])>>31)<<i;return m;
#endif
 }
 alignas(32) float nt[512],Oc[512],BT[64][256],LS[513*520];int LK=0;unsigned char P8[256][8];
 const float*LP[513];vector<float> lists;float mb[513];
 vector<vector<unsigned>> hist;vector<float> cs,base;vector<unsigned> ci,tab,hk;vector<float> sk,smp;vector<array<float,1>> dum;
 double occ=.8;float eps=1e-4,wbe=1,wlam=1;ll made=0,tried=0,dups=0,cands=0,batches=0;double best=-1,bestG=0;vector<int> route,freeRoute;double freeBest=-1;
 double stop=0,rs=0,rw=1e-9;int resolveEvery=80,RR=1,RS=5;double RQ=0;vector<char> due;double RT=3,soft=.3,damp=.6;vector<float> ly_,ln_;alignas(32) float L1[512][512],L2[512][512];
 void init(){
#ifdef __AVX2__
  __builtin_ia32_ldmxcsr(0x9fc0); // tiny numbers count as zero: they are very slow otherwise
#endif
  for(int m=0;m<256;m++){int n=0;for(int i=0;i<8;i++)if(m>>i&1)P8[m][n++]=i;for(;n<8;)P8[m][n++]=0;}}
 void occupancy(const Guide&G,int from){ // logs of the chance that an agent is still to come / already done, from position k on (by position and slot)
  const int KS=G.KS;ly_.resize(size_t(KS)*(N+2)+8);ln_.resize(ly_.size());static float y[520],z[520];
  for(int j=0;j<N;j++){int l=max(lo[j],from-1),h=hi[j]+1;if(l>=h)continue;float s=0;int n=0;for(int k=h;k>l;k--){if(k<h)s+=G.at(k,j);float q=min(1.f,max(0.f,s));y[n]=max(q,eps);z[n++]=max(1-q,eps);}
   for(int i=0;i<n;i+=8){Z a;memcpy(&a,y+i,32);a=vlg(a)*float(occ);memcpy(y+i,&a,32);memcpy(&a,z+i,32);a=vlg(a)*float(occ);memcpy(z+i,&a,32);}
   for(int i=0;i<n;i++)ly_[(h-i)*KS+G.slot[j]]=y[i],ln_[(h-i)*KS+G.slot[j]]=z[i];}
 }
 template<int WN>void run(Guide&G,int W){
  const int K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;const float cc=G.beta*INV_B/G.unit*G.mu;hist.assign(N,{});if(W>9999){for(auto*v:{&cs,&sk,&smp})v->reserve(10*W);for(auto*v:{&ci,&hk})v->reserve(10*W);}occupancy(G,0);
  {const float c=G.beta*.01,d=-.002*G.beta/G.unit;for(int i=0;i<N;i++)for(int j=0;j<N;j++)L2[j][i]=L1[i][j]=!UNI.empty()&&!UNI[i*N+j]?NO:c*float(sv(i,j))+d*float(rv(i,j))-float(G.beta);}
  static vector<St<WN>> cur,nx;if(W>9999)for(auto*v:{&cur,&nx})v->reserve(5*W);cur.assign(1,St<WN>{});float price=0;for(int j=0;j<N;j++)price+=PIN[j];cur[0].price=price;cur[0].last=K;
  alignas(32) int ag[520],ca[520];fill_n(ag,520,Guide::E);fill_n(ca,520,Guide::E);double loss=.2,depth=30;float offs=0;for(int i=0;i<512;i++)L1[Guide::E][i]=L2[Guide::E][i]=0;fill_n(LS+K*LK,K,0.f);
  double t0=stop>0?elapsed():0,spent=0;ll made0=made;
  due.assign(N+1,0);if(resolveEvery)for(int k=0,l=N;k+2<N;k++)if(RQ>0?(N-1-k<=RQ*l&&l-(N-1-k)>=5)||l-(N-1-k)>=resolveEvery:(k+1)%resolveEvery==0)due[k]=1,l=N-1-k;
  static U pm[512][WN];U H[WN];bool pc[512];struct MQ{float sc;unsigned id;};vector<MQ> mq;
  for(int k=0;k<N;k++){
   for(int j:G.out[k])if(ag[G.slot[j]]==j)ag[G.slot[j]]=Guide::E;
   for(int j:G.in[k]){int r=G.slot[j];ag[r]=j;alignas(32) float t[512];pick(t,L2[j],ca,K);for(int c=0;c<K;c++)LS[c*LK+r]=t[c];}
   for(int w=0;w<WN;w++)H[w]=0;for(int j:G.out[k+1])H[G.slot[j]>>6]|=1ull<<(G.slot[j]&63);
   const float Ts=G.T[k+1];const size_t n=cur.size();float pbar=0;{int c=0;for(size_t q=0;q<n;q+=1+n/64)pbar+=cur[q].price,c++;pbar/=c;}
   if(stop>0&&k>40&&!(k&7)&&made>made0){ // width follows the clock
    double now=elapsed(),each=(now-t0-spent)/(made-made0),left=stop-now;for(int i=k;i<N;i++)if(due[i])left-=rs/rw*(N-i-1);W=min(45000.,max(3000.,left/(N-k)/max(each,1e-9)));}
   LAP(0) // per slot terms
   float open=0,maxO=0,dl[512];const float*be=G.be+k*G.KS,*ly=&ly_[(k+1)*G.KS],*ln=&ln_[(k+1)*G.KS];
   for(int r=0;r<K;r++){int j=ag[r];pc[r]=false;if(j==Guide::E){nt[r]=NO;Oc[r]=dl[r]=0;continue;}
    float w=ly[r]-wlam*float(G.beta*(G.lam[j]+G.cen[j]));dl[r]=ln[r]-w;open+=w;Oc[r]=cc*O[j];maxO=max(maxO,Oc[r]);
    nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(PIN[j]*Ts-float(O[j])*PIN[j]+O[j]*pbar);
    for(int w=0;w<WN;w++)pm[r][w]=0;for(int p:pred_[j])if(hi[p]>=k){if(lo[p]<k)pm[r][G.slot[p]>>6]|=1ull<<(G.slot[p]&63),pc[r]=true;else nt[r]=NO;}}
   for(int g=0;g<n32;g++){float*t=BT[g];t[0]=0;for(int m=1;m<256;m++){int l=__builtin_ctz(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}
   LAP(1) // value of each state before the next agent is chosen
   base.resize(n);fill_n(mb,K+1,NO);mq.clear();tried+=n;
   for(size_t q=0;q<n;q++){const St<WN>&s=cur[q];const unsigned char*y=(const unsigned char*)s.b;float a=0,b=0,c=0,d=0;
    for(int g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];
    float x=s.v+open+((a+b)+(c+d))-cc*(s.tok-Ts)*s.price,dp=pbar-s.price;U m=0;for(int w=0;w<WN;w++)m|=H[w]&~s.b[w];
    if(__builtin_expect(m!=0,0)){int cnt=0,r=0;for(int w=0;w<WN;w++){U z=H[w]&~s.b[w];if(z)cnt+=__builtin_popcountll(z),r=w*64+__builtin_ctzll(z);}
     base[q]=NO;if(cnt==1)mq.push_back({x+nt[r]+LS[s.last*LK+r]+dp*Oc[r],unsigned(q<<9|r)});continue;}
    base[q]=x;x+=max(0.f,dp*maxO);if(x>mb[s.last])mb[s.last]=x;}
   LAP(2) // sorted successor lists, down to the depth that can matter
   float top=NO,mk[513];for(int c=0;c<=K;c++){if(mb[c]<=NO)continue;Z x=Z{}+NO;const Z*l=(const Z*)(LS+c*LK),*nz=(const Z*)nt;for(int i=0;i<n8;i++){Z y=l[i]+nz[i];x=y>x?y:x;}mk[c]=hm(x);top=max(top,mb[c]+mk[c]);}for(auto&x:mq)top=max(top,x.sc);
   const double want=W/(1-loss);size_t step=max<size_t>(1,n/min<size_t>(2000,max<size_t>(200,W/16)));float tau=-1e20f;if(top<=-1e25f){best=-1;return;}
   auto expand=[&](size_t q,float th,float*os,unsigned*oi)__attribute__((always_inline)){const St<WN>&s=cur[q];const float bs=base[q],dp=pbar-s.price,tp=bs+max(0.f,dp*maxO);const float*p=LP[s.last];int o=0;
     for(;tp+p[0]>th;p+=24){Z sc=bs+*(const Z*)p+dp*((const Z*)p)[1];I8 sl=((const I8*)p)[2],wd,ix=sl>>5;
      if(WN<=4){typedef int V8 __attribute__((vector_size(32),aligned(8)));I8 bb=*(const V8*)s.b;wd=__builtin_shuffle(bb,ix);}else for(int i=0;i<8;i++)wd[i]=((const int*)s.b)[ix[i]];
      int m=sign8((I8)(sc>th))&~sign8(wd<<(31-(sl&31)));typedef unsigned char B8 __attribute__((vector_size(8)));B8 pb;memcpy(&pb,P8[m],8);I8 pv=__builtin_convertvector(pb,I8);
      Z a=__builtin_shuffle(sc,pv);I8 b=__builtin_shuffle(sl|int(q<<9),pv);memcpy(os+o,&a,32);memcpy(oi+o,&b,32);o+=__builtin_popcount(m);}
     return o;};
   for(int att=0;;att++,depth*=2){
    const float loose=n*20<want||att>4?-1e20f:top-depth;lists.resize(size_t(K+1)*(K+16)*3+64);float*lp=lists.data();lp+=(-(size_t)lp/4)&7;
    for(int c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){const float cut=loose-mb[c];struct E2{float k;int r;}e[520];int m=0;const Z*l=(const Z*)(LS+c*LK),*nz=(const Z*)nt;
      if(mk[c]>cut)for(int i=0;i<n8;i++){Z y=l[i]+nz[i];for(int z=sign8((I8)(y>max(cut,-1e25f)));z;z&=z-1){int r=__builtin_ctz(z);e[m++]={y[r],i*8+r};}}
      if(m>24)sort(e,e+m,[](const E2&a,const E2&b){return a.k>b.k;});else for(int a=1;a<m;a++){E2 x=e[a];int b=a;for(;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}
      for(int a=0;a<m;a+=8,lp+=24)for(int i=0;i<8;i++){bool u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((int*)lp)[16+i]=u?e[a+i].r:0;}}
     for(int i=0;i<8;i++)lp[i]=NO,lp[8+i]=0,((int*)lp)[16+i]=0;lp+=24;}
    if(n*20<want){depth=60;break;}
    // threshold from a sample of the states
    smp.clear();static float os[1024];static unsigned oi[1024];for(size_t q=step/2;q<n;q+=step){if(base[q]<=NO)continue;int m=expand(q,loose,os,oi);for(int i=0;i<m;i++)smp.push_back(os[i]);}
    for(size_t q=step/2;q<mq.size();q+=step)if(mq[q].sc>loose)smp.push_back(mq[q].sc);
    size_t rk=want/step;if(smp.size()>rk+1){nth_element(smp.begin(),smp.begin()+rk,smp.end(),greater<float>());tau=smp[rk];depth=max(4.,1.3*(top-tau)+1);break;}
    if(loose<=-1e19f){depth=60;break;}
   }
   LAP(3)
   const size_t cap=2*size_t(want)+64*(K+16)+1024;if(cs.size()<cap)cs.resize(cap),ci.resize(cap);size_t nc=0;
   auto shrink=[&](size_t to){smp.assign(cs.begin(),cs.begin()+nc);nth_element(smp.begin(),smp.begin()+to,smp.end(),greater<float>());tau=smp[to];size_t m=0;for(size_t c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>tau;}nc=m;};
   for(size_t q=0;q<n;q++){if(base[q]>NO)nc+=expand(q,tau,&cs[nc],&ci[nc]);if(nc>2*size_t(want)+256)shrink(want);}
   for(auto&x:mq)if(x.sc>tau){cs[nc]=x.sc;ci[nc++]=x.id;if(nc>2*size_t(want)+256)shrink(want);}
   if(nc>1.25*want+64)shrink(want);cands+=nc;
   LAP(4)
   if(!nc){best=-1;return;}
   // children, one per (visited set, last agent)
   int lg=8;while((1u<<lg)<nc*2)lg++;tab.assign(1u<<lg,0);nx.resize(nc);hk.resize(nc);sk.resize(nc);unsigned m=0;const float off=offs;float mx=NO;
   for(size_t c=0;c<nc;c++){const unsigned id=ci[c],r=id&511;const St<WN>&s=cur[id>>9];const int j=ag[r];
    if(pc[r]){U z=0;for(int w=0;w<WN;w++)z|=pm[r][w]&~s.b[w];if(z)continue;}
    St<WN>&t=nx[m];for(int w=0;w<WN;w++)t.b[w]=(s.b[w]|(r>>6==unsigned(w)?1ull<<(r&63):0))&~H[w];
    static const U mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,0xD6E8FEB86659FD93ull,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};
    U h=r*0xFF51AFD7ED558CCDull;for(int w=0;w<WN;w++)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=0xD6E8FEB86659FD93ull;unsigned x=h>>(64-lg),tg=h&255;
    const float v=s.v+LS[s.last*LK+r]-cc*PIN[j]*s.tok-off;int at=-1;
    for(;tab[x];x=(x+1)&((1u<<lg)-1)){if((tab[x]&255)!=tg)continue;unsigned i=(tab[x]>>8)-1;const St<WN>&o=nx[i];bool e=o.last==int(r);for(int w=0;w<WN;w++)e&=o.b[w]==t.b[w];if(e){at=i;break;}}
    if(at>=0){dups++;if(v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=max(mx,v);continue;}
    t.v=v;t.tok=s.tok+O[j];t.price=s.price-PIN[j];t.last=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=max(mx,v);tab[x]=++m<<8|tg;}
   LAP(5)
   if(!m){best=-1;return;}
   loss=.7*loss+.3*min(.75,1-double(m)/nc);if(m>1.1*W+64){ // fewer duplicates than expected: back to the best W
    smp.assign(sk.begin(),sk.begin()+m);nth_element(smp.begin(),smp.begin()+W,smp.end(),greater<float>());float c=smp[W];unsigned o=0;for(unsigned i=0;i<m;i++)if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}
   made+=m;nx.resize(m);hist[k].assign(hk.begin(),hk.begin()+m);offs=mx;cur.swap(nx);
   for(int j:G.out[k])if(ca[G.slot[j]]==j)ca[G.slot[j]]=Guide::E;
   for(int j:G.in[k]){int c=G.slot[j];ca[c]=j;pick(LS+c*LK,L1[j],ag,K);}
   if(due[k]){LAP(0) double a=elapsed();resolve<WN>(G,k,cur);a=elapsed()-a;spent+=a;rs+=a;rw+=N-k-1;LAP(6)}
  }
  finish<WN>(cur);
 }
 template<int WN>void resolve(Guide&G,int k,vector<St<WN>>&cur){ // re-price the rest of the route for the present beam
  const int K=G.K;const float cc=G.beta*INV_B/G.unit*G.mu,Ts=G.T[k+1];const float*ly=&ly_[(k+1)*G.KS],*ln=&ln_[(k+1)*G.KS],*be=G.be+k*G.KS;static float dl[512];int who[512];fill_n(who,512,-1);for(int j=0;j<N;j++)if(lo[j]<=k&&hi[j]>k)who[G.slot[j]]=j;
  for(int r=0;r<K;r++)dl[r]=who[r]<0?0:ln[r]-ly[r]+wlam*float(G.beta*(G.lam[who[r]]+G.cen[who[r]]));
  vector<float> sc(cur.size());float top=NO;for(size_t q=0;q<cur.size();q++){auto&s=cur[q];float x=s.v-cc*(s.tok-Ts)*s.price+wbe*log(be[s.last]+1e-30f);for(int e=0;e<WN;e++)for(U b=s.b[e];b;b&=b-1)x+=dl[e*64+__builtin_ctzll(b)];sc[q]=x;top=max(top,x);}
  double tot=0;static float vis[512];memset(vis,0,sizeof vis);memset(G.start_,0,sizeof G.start_);G.t0=0;
  for(size_t q=0;q<cur.size();q++){double w=soft*(sc[q]-top);if(w<-12)continue;w=exp(w);auto&s=cur[q];tot+=w;G.start_[s.last]+=w;G.t0+=w*s.tok;for(int e=0;e<WN;e++)for(U b=s.b[e];b;b&=b-1)vis[e*64+__builtin_ctzll(b)]+=w;}
  for(int r=0;r<K;r++)G.start_[r]/=tot;G.t0/=tot;fill_n(G.want,N,1.);for(int j=0;j<N;j++)if(hi[j]<=k)G.want[j]=0;else if(lo[j]<=k)G.want[j]=max(0.,1-vis[G.slot[j]]/tot);
  G.k0=k;G.nh=0;double dt=G.t0-G.T[k+1];for(int m=k+1;m<=N;m++)G.T[m]+=dt*double(N-m)/(N-k-1.);
  G.sweep(RR,RS,RT,damp);occupancy(G,k+1);
 }
 template<int WN>void finish(vector<St<WN>>&cur){ // exact score of the most promising final states
  vector<int> id(cur.size());for(size_t i=0;i<id.size();i++)id[i]=i;int kp=min<int>(id.size(),60);nth_element(id.begin(),id.begin()+kp-1,id.end(),[&](int a,int b){return cur[a].v>cur[b].v;});best=freeBest=-1;
  for(int q=0;q<kp;q++){vector<int> r(N);unsigned c=id[q];for(int k=N;k--;){unsigned x=hist[k][c];r[k]=x&511;c=x>>9;}
   double g=0,e=0,t=L0,co=extra;for(int k=0;k<N;k++){if(k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*PIN[r[k]];t+=O[r[k]];}
   double f=(QQ*.001+g)/(QQ*.001+100.*(N-1))*100*exp(-co*INV_B-.002*e);if(f>freeBest)freeBest=f,freeRoute=r,bestG=g;if(co<=Bud&&f>best)best=f,route=r;}
 }
 void go(Guide&G,int W){G.K<=128?run<2>(G,W):G.K<=256?run<4>(G,W):run<8>(G,W);}
};
