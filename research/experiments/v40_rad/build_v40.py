src = open("research/sources/former_names/solver_v39b.cpp").read().replace("\r\n", "\n")

# 1. Flat CSR precedence + HAS_PREC
src = src.replace("static vector<vector<int>>succ,pred;", """static vector<vector<int>>succ,pred;
static bool HAS_PREC=false;
static int succOff[506],predOff[506];
static vector<int>succFlat,predFlat;
static void buildPrecCSR(){
 HAS_PREC=false;succFlat.clear();predFlat.clear();
 for(int u=0;u<N;++u){
  succOff[u]=(int)succFlat.size();for(int v:succ[u])succFlat.push_back(v);
  predOff[u]=(int)predFlat.size();for(int v:pred[u])predFlat.push_back(v);
  if(!succ[u].empty())HAS_PREC=true;
 }
 succOff[N]=(int)succFlat.size();predOff[N]=(int)predFlat.size();
}""", 1)
src = src.replace(" propagateWindows();", " propagateWindows();\n buildPrecCSR();", 1)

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
new_pb = """static inline bool precedenceBlock(const State&s,const Move&m){
 if(!HAS_PREC)return true;
 int a=m.a,b=m.b,c=m.c,lenA=b-a,lenB=c-b+1;
 const int* __restrict__ sp=s.p.data();const int* __restrict__ spos=s.pos.data();
 if(lenA<=lenB){
  const int* __restrict__ sf=succFlat.data();const unsigned span=(unsigned)(c-b);
  for(int k=a;k<b;++k){int u=sp[k],e=succOff[u+1];for(int i=succOff[u];i<e;++i)if((unsigned)(spos[sf[i]]-b)<=span)return false;}
 }else{
  const int* __restrict__ pf=predFlat.data();const unsigned span=(unsigned)(b-1-a);
  for(int k=b;k<=c;++k){int u=sp[k],e=predOff[u+1];for(int i=predOff[u];i<e;++i)if((unsigned)(spos[pf[i]]-a)<=span)return false;}
 }
 return true;
}"""
assert old_pb in src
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
assert old_ps in src
src = src.replace(old_ps, new_ps, 1)

# 2. 8-wide int16_t SIMD + !total half-bandwidth WindowPenalty::run + aligned prefix
old_wp_hdr = """ int total=0,prefix[505]={
 }
 ,D[505],multiplier[505];"""
new_wp_hdr = """ int total=0;
 alignas(32) int prefix[528]={};
 alignas(32) int D[528],multiplier[528];"""
assert old_wp_hdr in src
src = src.replace(old_wp_hdr, new_wp_hdr, 1)

old_run = """ template<class Reject>bool run(int from,int to,int sh,int&diff,Reject&reject)const{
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
 }"""
new_run = """ template<class Reject>inline bool run(int from,int to,int sh,int&diff,Reject&reject)const{
  const int16_t* __restrict__ lk=LOK;
  const int16_t* __restrict__ hk=HIK;
  const int16_t* __restrict__ wt=weight;
  const int16_t sh16=(int16_t)sh;
  if(!total){
   const int16_t* __restrict__ arr=sh>0?hk:lk;
   const int16_t off=sh>0?sh16:(int16_t)(-sh16);
   for(int j0=from;j0<=to;j0+=16){
    int16_t mx=0;uint16_t sum=0;
    if(j0+15<=to){
     for(int j=j0;j<j0+16;++j){
      int16_t v=(int16_t)(arr[j]+off);
      int16_t w=v>0?v:(int16_t)0;
      mx=w>mx?w:mx;sum=(uint16_t)(sum+(uint16_t)w*(uint16_t)wt[j]);
     }
    }else{
     for(int j=j0;j<=to;++j){
      int16_t v=(int16_t)(arr[j]+off);
      int16_t w=v>0?v:(int16_t)0;
      mx=w>mx?w:mx;sum=(uint16_t)(sum+(uint16_t)w*(uint16_t)wt[j]);
     }
    }
    if(mx>8)return false;
    diff+=sum;
    if(reject(diff))return false;
   }
   return true;
  }
  for(int j0=from;j0<=to;j0+=16){
   int16_t mx=0;uint16_t sum=0;
   if(j0+15<=to){
    for(int j=j0;j<j0+16;++j){
     int16_t a=(int16_t)(lk[j]-sh16),b=(int16_t)(hk[j]+sh16);
     int16_t v=a>b?a:b;int16_t w=v>0?v:(int16_t)0;
     mx=w>mx?w:mx;sum=(uint16_t)(sum+(uint16_t)w*(uint16_t)wt[j]);
    }
   }else{
    for(int j=j0;j<=to;++j){
     int16_t a=(int16_t)(lk[j]-sh16),b=(int16_t)(hk[j]+sh16);
     int16_t v=a>b?a:b;int16_t w=v>0?v:(int16_t)0;
     mx=w>mx?w:mx;sum=(uint16_t)(sum+(uint16_t)w*(uint16_t)wt[j]);
    }
   }
   if(mx>8)return false;
   diff+=sum;
   if(reject(diff))return false;
  }
  return true;
 }"""
assert old_run in src
src = src.replace(old_run, new_run, 1)

# 3. Restrict-assisted turn() + skip invQG division when dGi == 0
old_turn = """ ll o=s.PO[m.a],r=s.PP[m.a];
 for(int k=m.a;k<=m.c;k++){
  int v=s.p[k];auto&z=data0[v];s.pos[v]=k;
  s.PO[k+1]=o+=z.o;
  s.PP[k+1]=r+=z.p;
  int l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.weight[k]=w.multiplier[v];
  w.D[k]=b*max(0,max(l,h));
 }
 if(w.total){
  if(!was)fill(w.prefix+1,w.prefix+m.a+1,0);
  int start=w.prefix[m.a];
  for(int k=m.a;k<=m.c;k++)w.prefix[k+1]=start+=w.D[k];
  if(!was)fill(w.prefix+m.c+2,w.prefix+N+1,start);
  else if(diff)for(int k=m.c+2;k<=N;k++)w.prefix[k]+=diff;
 }
 s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();"""
new_turn = """ int* __restrict__ sp=s.p.data();int* __restrict__ spos=s.pos.data();
 ll* __restrict__ sPO=s.PO.data();ll* __restrict__ sPP=s.PP.data();
 int16_t* __restrict__ wL=w.LOK;int16_t* __restrict__ wH=w.HIK;int16_t* __restrict__ wW=w.weight;
 int* __restrict__ wD=w.D;const int* __restrict__ wM=w.multiplier;
 ll o=sPO[m.a],r=sPP[m.a];
 for(int k=m.a;k<=m.c;++k){
  int v=sp[k];const auto&z=data0[v];spos[v]=k;
  sPO[k+1]=o+=z.o;
  sPP[k+1]=r+=z.p;
  int l=z.e-k,h=k-z.l,b=wM[v];
  wL[k]=(int16_t)l;wH[k]=(int16_t)h;wW[k]=(int16_t)b;
  int mx=l>h?l:h;
  wD[k]=mx>0?b*mx:0;
 }
 if(w.total){
  int* __restrict__ wp=w.prefix;
  if(!was)memset(wp+1,0,sizeof(int)*m.a);
  int start=wp[m.a];
  for(int k=m.a;k<=m.c;++k)wp[k+1]=start+=wD[k];
  if(!was)for(int k=m.c+2;k<=N;++k)wp[k]=start;
  else if(diff)for(int k=m.c+2;k<=N;++k)wp[k]+=diff;
 }
 s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;
 if(m.dGi)s.syncGE();else s.E=s.Ei*0.001;"""
assert old_turn in src
src = src.replace(old_turn, new_turn, 1)

# 4. Early-exit integer reject threshold in chainStep AND anneal!
old_cs = """   int p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;"""
new_cs = """   auto rejH=[&](int x){return rem<=pressure*x+bound;};
   int p=w.delta(s,h,d,rejH);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;"""
assert old_cs in src
src = src.replace(old_cs, new_cs, 1)

# Save v40_exact (100% byte-identical to v39b!)
open("research/sources/former_names/solver_v40_exact.cpp", "w").write(src)

# Save v40a (exact + cutoff 0.885)
s40a = src.replace("double cutoff=.82;", "double cutoff=.885;", 1)
open("research/sources/former_names/solver_v40a.cpp", "w").write(s40a)

# Save v40b (exact + cutoff 0.885 + nobraid)
s40b = s40a.replace("const int mode=1,width=4,bias=6;", "const int mode=0,width=4,bias=6;", 1)
s40b = s40b.replace("rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);", "rerank(s,(u+1)%N);", 1)
open("research/sources/former_names/solver_v40b.cpp", "w").write(s40b)

# Save v40c (exact + cutoff 0.82 + nobraid)
s40c = src.replace("const int mode=1,width=4,bias=6;", "const int mode=0,width=4,bias=6;", 1)
s40c = s40c.replace("rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);", "rerank(s,(u+1)%N);", 1)
open("research/sources/former_names/solver_v40c.cpp", "w").write(s40c)
print("Wrote solver_v40_exact, v40a, v40b, v40c OK!")

# Patch ALL 4 files with: (A) short-side-first in WindowPenalty::delta, (B) knownV skipping recursive w.delta in chainStep,
# (C) cost>B check before w.delta + hoisted slope/pInvB in chainStep!
def apply_extra_exact(path):
    s = open(path).read()
    # A. Short-side-first (bigger shift first!) in WindowPenalty::delta
    old_d0 = "  int diff=-old;\n  if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;\n  return diff;"
    new_d0 = "  int diff=-old;\n  if(b-a<=c-b+1){if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;}\n  else{if(!run(b,c,a-b,diff,reject)||!run(a,b-1,c-b+1,diff,reject))return forbidden;}\n  return diff;"
    assert old_d0 in s
    s = s.replace(old_d0, new_d0, 1)

    # B. Pass knownV into chainStep to skip redundant recursive w.delta!
    old_cs_sig = "static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){\n int old=w.before(m);\n oldKey[depth]={s.cost,s.Gi,s.Ei};\n\n auto no=[](int){return false;};\n int v=w.delta(s,m,old,no);\n if(v==w.forbidden)return false;"
    new_cs_sig = "static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth,int knownV=-1000000000){\n oldKey[depth]={s.cost,s.Gi,s.Ei};\n auto no=[](int){return false;};\n int v=(knownV!=-1000000000)?knownV:w.delta(s,m,w.before(m),no);\n if(v==w.forbidden)return false;"
    assert old_cs_sig in s
    s = s.replace(old_cs_sig, new_cs_sig, 1)

    # C. Hoist slope/pInvB, budget check before w.delta, save moreV and pass into recursive chainStep!
    old_more = "  Move more;int arg1=N,arg2=N;"
    new_more = "  Move more;int arg1=N,arg2=N,moreV=-1000000000;\n  const double slope=0.001*s.invQG,pInvB=price*INV_B;"
    assert old_more in s
    s = s.replace(old_more, new_more, 1)

    old_rem = """   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;
   int d=w.before(h);
   if(rem+pressure*d<=bound)continue;
   auto rejH=[&](int x){return rem<=pressure*x+bound;};"""
    new_rem = """   if(h.dC>0&&s.cost+h.dC>B)continue;
   double rem=room+h.dGi*slope-.000002*h.dEi-h.dC*pInvB;
   int d=w.before(h);
   double marg=rem-bound;
   if(marg+pressure*d<=0)continue;
   auto rejH=[marg,pressure](int x){return pressure*x>=marg;};"""
    assert old_rem in s
    s = s.replace(old_rem, new_rem, 1)

    old_set = "    best=gain;more=h;remain=val;arg1=x;arg2=y;bound=max(bound,best-ceiling);"
    new_set = "    best=gain;more=h;moreV=p;remain=val;arg1=x;arg2=y;bound=max(bound,best-ceiling);"
    assert old_set in s
    s = s.replace(old_set, new_set, 1)

    old_rec = "   if(chainStep(s,w,more,remain,price,pressure,depth-1))return true;"
    new_rec = "   if(chainStep(s,w,more,remain,price,pressure,depth-1,moreV))return true;"
    assert old_rec in s
    s = s.replace(old_rec, new_rec, 1)

    open(path, "w").write(s)

for p in ["research/sources/former_names/solver_v40_exact.cpp", "research/sources/former_names/solver_v40a.cpp",
          "research/sources/former_names/solver_v40b.cpp", "research/sources/former_names/solver_v40c.cpp"]:
    apply_extra_exact(p)
print("Applied extra exact speedups (short-side-first + knownV + budget-before-delta) to all 4 v40 files!")
