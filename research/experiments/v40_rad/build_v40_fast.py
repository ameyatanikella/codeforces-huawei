src = open("research/sources/former_names/solver_v39b.cpp").read().replace("\r\n", "\n")

# 1. Add flat CSR precedence arrays + HAS_PREC flag right after succ/pred declarations!
anchor_sp = "static vector<vector<int>>succ,pred;"
assert anchor_sp in src
csr_decl = """static vector<vector<int>>succ,pred;
static bool HAS_PREC=false;
static int succOff[506],predOff[506];
static vector<int>succFlat,predFlat;
static void buildPrecCSR(){
 HAS_PREC=false;
 succFlat.clear();predFlat.clear();
 for(int u=0;u<N;++u){
  succOff[u]=(int)succFlat.size();
  for(int v:succ[u])succFlat.push_back(v);
  predOff[u]=(int)predFlat.size();
  for(int v:pred[u])predFlat.push_back(v);
  if(!succ[u].empty())HAS_PREC=true;
 }
 succOff[N]=(int)succFlat.size();
 predOff[N]=(int)predFlat.size();
}"""
src = src.replace(anchor_sp, csr_decl, 1)

# Call buildPrecCSR() right after propagateWindows() in main()
anchor_pw = " propagateWindows();"
assert anchor_pw in src
src = src.replace(anchor_pw, " propagateWindows();\n buildPrecCSR();", 1)

# 2. Optimize precedenceBlock and precedenceSwap using HAS_PREC + flat CSR + unsigned range check!
old_pb = """static inline bool precedenceBlock(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.c,lenA=b-a,lenB=c-b+1;
 if(lenA<=lenB){
  for(int k=a;k<b;k++)for(int y:succ[s.p[k]]){
   int q=s.pos[y];
   if(q>=b&&q<=c)return false;
  }
 }
 else{
  for(int k=b;k<=c;k++)for(int x:pred[s.p[k]]){
   int q=s.pos[x];
   if(q>=a&&q<b)return false;
  }
 }
 return true;
}"""
assert old_pb in src
new_pb = """static inline bool precedenceBlock(const State&s,const Move&m){
 if(!HAS_PREC)return true;
 int a=m.a,b=m.b,c=m.c,lenA=b-a,lenB=c-b+1;
 const int* __restrict__ sp=s.p.data();
 const int* __restrict__ spos=s.pos.data();
 if(lenA<=lenB){
  const int* __restrict__ sf=succFlat.data();
  const unsigned span=(unsigned)(c-b);
  for(int k=a;k<b;++k){
   int u=sp[k],e=succOff[u+1];
   for(int i=succOff[u];i<e;++i)
    if((unsigned)(spos[sf[i]]-b)<=span)return false;
  }
 }else{
  const int* __restrict__ pf=predFlat.data();
  const unsigned span=(unsigned)(b-1-a);
  for(int k=b;k<=c;++k){
   int u=sp[k],e=predOff[u+1];
   for(int i=predOff[u];i<e;++i)
    if((unsigned)(spos[pf[i]]-a)<=span)return false;
  }
 }
 return true;
}"""
src = src.replace(old_pb, new_pb, 1)

old_ps = """static inline bool precedenceSwap(const State&s,const Move&m){
 int p1=m.a,p2=m.c,x=s.p[p1],y=s.p[p2];
 for(int z:succ[x]){
  int q=s.pos[z];
  if(q>p1&&q<=p2)return false;
 }
 for(int z:pred[y]){
  int q=s.pos[z];
  if(q>=p1&&q<p2)return false;
 }
 return true;
}"""
assert old_ps in src
new_ps = """static inline bool precedenceSwap(const State&s,const Move&m){
 if(!HAS_PREC)return true;
 int p1=m.a,p2=m.c,x=s.p[p1],y=s.p[p2];
 const int* __restrict__ spos=s.pos.data();
 {const int* __restrict__ sf=succFlat.data();int e=succOff[x+1];unsigned span=(unsigned)(p2-p1-1);
  for(int i=succOff[x];i<e;++i)if((unsigned)(spos[sf[i]]-(p1+1))<=span)return false;}
 {const int* __restrict__ pf=predFlat.data();int e=predOff[y+1];unsigned span=(unsigned)(p2-1-p1);
  for(int i=predOff[y];i<e;++i)if((unsigned)(spos[pf[i]]-p1)<=span)return false;}
 return true;
}"""
src = src.replace(old_ps, new_ps, 1)

# 3. Optimize WindowPenalty with 16-element aligned block-max (blkL[34], blkH[34])!
# Exact bit-for-bit identical result to original WindowPenalty::run/delta/update!
old_wp = """struct WindowPenalty{
 static constexpr int forbidden=1000000;
 bool freeAll=false;
 int total=0,prefix[505]={
 }
 ,D[505],multiplier[505];
 alignas(32) int16_t LOK[528],HIK[528],weight[528];
 void adjust(const State&s){
  for(int k=0;k<N;++k){
   int&w=multiplier[s.p[k]];
   w=clamp(w+(D[k]?2:-1),4,20);
  }
  init(s);
  for(int k=0;k<N;++k)prefix[k+1]=prefix[k]+D[k];
  total=prefix[N];
 }
 static int distance(int v,int k){
  return max({
   0,lo[v]-k,k-hi[v]
  }
  );
 }
 void refresh(const State&s,int k){
  int v=s.p[k];
  LOK[k]=lo[v]-k;
  HIK[k]=k-hi[v];
  weight[k]=multiplier[v];
  D[k]=weight[k]*distance(v,k);
 }
 void init(const State&s){
  for(int k=0;k<N;++k)refresh(s,k);
 }
 int before(const Move&m)const{
  return total?prefix[m.c+1]-prefix[m.a]:0;
 }
 template<class Reject>bool run(int from,int to,int sh,int&diff,Reject&reject)const{
  for(int j0=from;j0<=to;j0+=16){
   int mx=0,sum=0;
   if(j0+15<=to){
    for(int j=j0;j<j0+16;j++){
     int w=max(0,max(LOK[j]-sh,HIK[j]+sh));mx=max(mx,w);sum+=w*weight[j];
    }
   }else{
    for(int j=j0;j<=to;j++){
     int w=max(0,max(LOK[j]-sh,HIK[j]+sh));mx=max(mx,w);sum+=w*weight[j];
    }
   }
   if(mx>8)return false;
   diff+=sum;
   if(reject(diff))return false;
  }
  return true;
 }
 template<class Reject>int delta(const State&s,const Move&m,int old,Reject reject)const{
  if(freeAll)return 0;
  const int a=m.a,b=m.b,c=m.c;
  if(m.type==2){
   int j=m.j,d=c+1,z=-old;
   if(!run(a,b-1,d-b,z,reject)||!run(j,c,a-j,z,reject)||!run(b,j-1,d-j-b+a,z,reject))return forbidden;
   return z;
  }
  if(m.type){
   int x=s.p[a],y=s.p[c],u=distance(x,c),v=distance(y,a);
   if(max(u,v)>8)return forbidden;
   return weight[a]*u+weight[c]*v-D[a]-D[c];
  }
  int diff=-old;
  if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;
  return diff;
 }
 void update(const State&s,const Move&m,int diff){
  if(freeAll)return;
  const int was=total;
  total+=diff;
  const int a=m.a,c=m.c;
  if(m.type==1){
   refresh(s,a);
   refresh(s,c);
  }
  else for(int k=a;k<=c;++k)refresh(s,k);
  // Only the changed interval requires a serial prefix calculation.
  // Every later prefix differs from its old value by exactly diff.
  if(total){
   for(int k=was?a:0;k<=(was?c:N-1);++k)prefix[k+1]=prefix[k]+D[k];
   if(was&&diff)for(int k=c+2;k<=N;k++)prefix[k]+=diff;
  }
 }
}"""
assert old_wp in src

new_wp = """struct WindowPenalty{
 static constexpr int forbidden=1000000;
 bool freeAll=false;
 int total=0;
 alignas(32) int prefix[528]={};
 alignas(32) int D[528],multiplier[528];
 alignas(32) int16_t LOK[528],HIK[528],weight[528];
 alignas(32) int16_t blkL[34],blkH[34];
 inline void rebuildBlk(int b){
  int s=b<<4,e=min(N,s+16);
  int16_t ml=-30000,mh=-30000;
  for(int j=s;j<e;++j){if(LOK[j]>ml)ml=LOK[j];if(HIK[j]>mh)mh=HIK[j];}
  blkL[b]=ml;blkH[b]=mh;
 }
 inline void rebuildBlks(int a,int c){
  int b0=a>>4,b1=c>>4;
  for(int b=b0;b<=b1;++b)rebuildBlk(b);
 }
 void adjust(const State&s){
  for(int k=0;k<N;++k){
   int&w=multiplier[s.p[k]];
   w=clamp(w+(D[k]?2:-1),4,20);
  }
  init(s);
  for(int k=0;k<N;++k)prefix[k+1]=prefix[k]+D[k];
  total=prefix[N];
 }
 static inline int distance(int v,int k){
  int l=lo[v]-k,h=k-hi[v];
  int m=l>h?l:h;
  return m>0?m:0;
 }
 inline void refresh(const State&s,int k){
  int v=s.p[k];
  int l=LOK[k]=lo[v]-k;
  int h=HIK[k]=k-hi[v];
  int w=weight[k]=multiplier[v];
  int m=l>h?l:h;
  D[k]=m>0?w*m:0;
 }
 void init(const State&s){
  for(int k=0;k<N;++k)refresh(s,k);
  if(N>0)rebuildBlks(0,N-1);
 }
 inline int before(const Move&m)const{
  return total?prefix[m.c+1]-prefix[m.a]:0;
 }
 template<class Reject>inline bool run(int from,int to,int sh,int&diff,Reject&reject)const{
  const int16_t* __restrict__ lk=LOK;
  const int16_t* __restrict__ hk=HIK;
  const int16_t* __restrict__ wt=weight;
  int j=from;
  // Leading partial block up to 16-alignment
  int rem=j&15;
  if(rem){
   int b=j>>4;
   int end=min(to,(b<<4)+15);
   if(blkL[b]-sh>0||blkH[b]+sh>0){
    int mx=0,sum=0;
    for(int i=j;i<=end;++i){
     int a=lk[i]-sh,c=hk[i]+sh;int w=a>c?a:c;
     if(w>0){if(w>mx)mx=w;sum+=w*wt[i];}
    }
    if(mx>8)return false;
    diff+=sum;
    if(reject(diff))return false;
   }
   j=end+1;
  }
  // Full 16-element aligned blocks: 1-cycle reject or 1-cycle skip!
  int b=j>>4;
  for(;j+15<=to;j+=16,++b){
   int ml=blkL[b]-sh,mh=blkH[b]+sh;
   int bm=ml>mh?ml:mh;
   if(bm>8)return false;
   if(bm<=0)continue;
   int sum=0;
   for(int i=j;i<j+16;++i){
    int a=lk[i]-sh,c=hk[i]+sh;int w=a>c?a:c;
    if(w>0)sum+=w*wt[i];
   }
   diff+=sum;
   if(reject(diff))return false;
  }
  // Trailing partial block
  if(j<=to){
   if(blkL[b]-sh>0||blkH[b]+sh>0){
    int mx=0,sum=0;
    for(int i=j;i<=to;++i){
     int a=lk[i]-sh,c=hk[i]+sh;int w=a>c?a:c;
     if(w>0){if(w>mx)mx=w;sum+=w*wt[i];}
    }
    if(mx>8)return false;
    diff+=sum;
    if(reject(diff))return false;
   }
  }
  return true;
 }
 template<class Reject>inline int delta(const State&s,const Move&m,int old,Reject reject)const{
  if(freeAll)return 0;
  const int a=m.a,b=m.b,c=m.c;
  if(m.type==2){
   int j=m.j,d=c+1,z=-old;
   if(!run(a,b-1,d-b,z,reject)||!run(j,c,a-j,z,reject)||!run(b,j-1,d-j-b+a,z,reject))return forbidden;
   return z;
  }
  if(m.type){
   int x=s.p[a],y=s.p[c],u=distance(x,c),v=distance(y,a);
   if(max(u,v)>8)return forbidden;
   return weight[a]*u+weight[c]*v-D[a]-D[c];
  }
  int diff=-old;
  if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;
  return diff;
 }
 void update(const State&s,const Move&m,int diff){
  if(freeAll)return;
  const int was=total;
  total+=diff;
  const int a=m.a,c=m.c;
  if(m.type==1){
   refresh(s,a);rebuildBlk(a>>4);
   refresh(s,c);rebuildBlk(c>>4);
  }
  else{
   for(int k=a;k<=c;++k)refresh(s,k);
   rebuildBlks(a,c);
  }
  if(total){
   for(int k=was?a:0;k<=(was?c:N-1);++k)prefix[k+1]=prefix[k]+D[k];
   if(was&&diff)for(int k=c+2;k<=N;k++)prefix[k]+=diff;
  }
 }
}"""
src = src.replace(old_wp, new_wp, 1)

# 4. Maintain blkL/blkH inside turn() too!
old_turn_tail = """  int l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.weight[k]=w.multiplier[v];
  w.D[k]=b*max(0,max(l,h));
 }"""
assert old_turn_tail in src
new_turn_tail = """  int l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.weight[k]=w.multiplier[v];
  int mx=l>h?l:h;
  w.D[k]=mx>0?b*mx:0;
 }
 w.rebuildBlks(m.a,m.c);"""
src = src.replace(old_turn_tail, new_turn_tail, 1)

# 5. Early-exit reject lambda in chainStep line 1642!
old_cs_d = """   int p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;"""
assert old_cs_d in src
new_cs_d = """   auto rejH=[&](int x){return rem<=pressure*x+bound;};
   int p=w.delta(s,h,d,rejH);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;"""
src = src.replace(old_cs_d, new_cs_d, 1)

open("research/sources/former_names/solver_v40_fast.cpp", "w").write(src)
print("Built research/sources/former_names/solver_v40_fast.cpp OK!")
