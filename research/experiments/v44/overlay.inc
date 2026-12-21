// Common agents in order divide an old search snapshot and the incumbent
// into variable-length intervals. Make a joint binary choice in all the
// intervals that exchange agents. A chosen interval includes its right
// anchor, so every new edge belongs to exactly one interval.
struct Overlay{
 static constexpr int Width=9,K=1<<Width;
 struct Block{
  int a,b,lo,hi;ll o,p;double merit;
 };
 struct Label{double z;ll o;int t,mask;};
 int ends[505],lis[505],back[505],aa[505],bb[505],x[505],y[505],uf[505];
 int first[505],last[505],bit[505],zero[505],one[505],m;
 Label front[2][K];
 int at[K],tag[K]={},serial=0;
 unsigned char choice[505][K];
 long long jobs=0,wide=0,solved=0,nlabels=0,pass=0,win=0;
 int root(int i){while(i!=uf[i])i=uf[i]=uf[uf[i]];return i;}
 template<class Seq>bool split(const State&s,const Seq&q,int cap){
  int len=0;
  for(int i=0;i<N;i++){
   int k=s.pos[q[i]];
   int j=lower_bound(ends,ends+len,k)-ends;
   ends[j]=k;back[i]=j?lis[j-1]:-1;lis[j]=i;len+=j==len;
  }
  int h=lis[len-1];m=len+1;aa[m]=bb[m]=N;
  for(int j=len;j;j--){aa[j]=s.pos[q[h]]+1;bb[j]=h+1;h=back[h];}
  aa[0]=bb[0]=0;
  for(int i=0;i<m;i++){
   for(int k=aa[i];k<aa[i+1];++k)x[s.p[k]]=i;
   for(int k=bb[i];k<bb[i+1];++k)y[q[k]]=i;
   uf[i]=i;first[i]=m;last[i]=-1;bit[i]=one[i]=zero[i]=0;
  }
  for(int u=0;u<N;u++)if(x[u]!=y[u]){
   int a=root(x[u]),b=root(y[u]);uf[max(a,b)]=min(a,b);
  }
  for(int i=0;i<m;i++){
   int j=uf[i]=root(i);first[j]=min(first[j],i);last[j]=i;
  }
  unsigned active=0;
  for(int i=0;i<m;i++){
   int j=uf[i];
   if(j==i){
    bool same=aa[i+1]-aa[i]==bb[i+1]-bb[i];
    for(int t=aa[i];t<aa[i+1]&&same;t++)same=s.p[t]==q[bb[i]+t-aa[i]];
    if(same)continue;
    if(__builtin_popcount(active)>=cap)return false;
    bit[i]=int((active+1u)&~active);active|=bit[i];
   }else bit[i]=bit[j];
   if(i==last[j])active&=~bit[i];
  }
  auto implies=[&](int u,int v){
   int a=uf[x[u]],b=uf[x[v]];
   if(a>b)one[a]|=bit[b];else if(a<b)zero[b]|=bit[a];
  };
  for(int a=0;a<N;a++)if(x[a]!=y[a])for(int b:succ[a]){
   if(y[a]>x[b])implies(a,b);
   if(x[a]>y[b])implies(b,a);
  }
  return true;
 }
 template<class Seq>Block block(const Seq&q,int a,int b,double slope,double price){
  Block r={a,b,0,N,0,0,0.};ll cost=0;
  for(int i=a;i<b;i++){
   int v=q[i];r.lo=max(r.lo,lo[v]+a-i);r.hi=min(r.hi,hi[v]+a-i);
   cost+=r.o*PIN[v];r.o+=O[v];r.p+=PIN[v];
   if(i){auto e=sr(q[i-1],v);r.merit+=(e&131071)*slope-(e>>17)*.000002;}
  }
  r.merit-=cost*price;
  return r;
 }
 template<class Seq>bool solve(State&s,const Seq&q,int cap=Width,WindowPenalty*pen=nullptr,double pressure=0.,double price=1.){
  ++jobs;if(!split(s,q,cap)){++wide;return false;}
  ++solved;
  int n=1;Label *p=front[0],*r=front[1];p[0]={0.,0,0,0};
  const double slope=s.invQG*.001,priceB=price*INV_B;
  for(int i=0;i<m;i++){
   int a=bit[i],t=uf[i];bool open=a&&i==t,close=a&&i==last[t];
   Block z[2];z[0]=block(s.p,aa[i],aa[i+1],slope,priceB);
   if(a)z[1]=block(q,bb[i],bb[i+1],slope,priceB);
   int k=0;++serial;
   for(int j=0;j<n;++j){
    Label w=p[j];
    for(int h=0;h<=open;++h){
     int mask=w.mask|(h?a:0);bool b=mask&a;
     if(open&&((b?(mask&one[i])!=one[i]:bool(mask&zero[i]))))continue;
     Block&f=z[b];int pos=w.t;
     if(pos<f.lo||pos>f.hi){
      if(!pen||pos<f.lo-8||pos>f.hi+8)continue;
     }
     double val=w.z+f.merit-double(w.o*f.p)*priceB;
     if(pos<f.lo||pos>f.hi){
      int fee=0;
      for(int l=f.a;l<f.b;l++){
       int v=b?q[l]:s.p[l];fee+=pen->multiplier[v]*WindowPenalty::distance(v,pos+l-f.a);
      }
      val-=pressure*fee;
     }
     int next=close?(mask^int(b)*a):mask,idx=k;
     if(close&&tag[next]==serial){
      idx=at[next];if(val<=r[idx].z)continue;
     }else{
      ++k;
      if(close)tag[next]=serial,at[next]=idx;
     }
     if(close)choice[i][next]=b;
     r[idx]={val,w.o+f.o,pos+f.b-f.a,next};
    }
   }
   if(!k)return false;
   nlabels+=k;n=k;swap(r,p);
  }
  ++pass;
  int mask=0;
  vector<int>ans(N);int k=N;
  for(int i=m;i-->0;){
   int a=bit[i];
   if(a&&i==last[uf[i]]&&choice[i][mask])mask|=a;
   if(mask&a)for(int j=bb[i+1];j-->bb[i];)ans[--k]=q[j];
   else for(int j=aa[i+1];j-->aa[i];)ans[--k]=s.p[j];
   if(i==uf[i])mask&=~a;
  }
  if(k||mask)abort();
  // audit
  ll c=fullCost(ans);
  double G,E;fullGE(ans,G,E);
  ll fixed=0;
  int charge=0;
  for(int i=0;i<N;i++){
   int v=ans[i];fixed+=L0*PIN[v]+O[v]*POUT[v];
   if(pen)charge+=pen->multiplier[v]*WindowPenalty::distance(v,i);
  }
  double zz=G*s.invQG-.002*E-priceB*(c-fixed)-pressure*charge;
  if(abs(zz-p[0].z)>1e-8||(!pen&&!validOrder(ans)))abort();
  // end audit
  if(s.p==ans)return false;
  if(c>B)return false;
  State b;b.init(ans);
  if(!charge)offerBest(b);
  if(b.F()-s.F()+(s.cost-c)*(price-1.)*INV_B+pressure*((pen?pen->total:0)-charge)<=1e-12)return false;
  s=std::move(b);++win;
  if(pen){
   pen->init(s);pen->total=charge;
   if(charge)for(int i=0;i<N;++i)pen->prefix[i+1]=pen->prefix[i]+pen->D[i];
  }
  return true;
 }
};
