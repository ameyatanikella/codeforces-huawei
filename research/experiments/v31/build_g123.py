from pathlib import Path

f1 = Path('research/experiments/v31/v31_f1.cpp').read_text()

# G1 = pure v31_f1
Path('research/experiments/v31/v31_g1.cpp').write_text(f1)

# G2 = v31_f1 + mid-SA splice feedback (frac>=0.72, 18ms) + full-stash end splice + focused MAOM (diagram W=128 + reinsertK)
g2 = f1
g2 = g2.replace('static State stash[64];', 'static int splice(State&s,const State&D,double stop,int limit,double mul);\nstatic State stash[64];', 1)
g2 = g2.replace(' long accepted=0,iters=0;', ' long accepted=0,iters=0;\n bool midSpliced=false;', 1)
old_hook = '   if(N>=20&&(iters&16383)==0){'
new_hook = '''   if(mainPass&&shortlist&&!midSpliced&&frac>=0.72&&ns>=4&&!BEST.p.empty()){
    midSpliced=true;
    double spStop=min(deadline,elapsed()+0.018);
    State cand=BEST;
    double b0=BEST_F;
    for(int j=0;j<min(ns,16)&&elapsed()<spStop;j++)
     splice(cand,stash[(ns-1-j)%64],spStop,153,1.);
    if(BEST_F>b0+1e-12){
     s=BEST;
     if(soft){win.init(s);win.total=0;fill_n(win.prefix,N+1,0);}
    }
   }
   if(N>=20&&(iters&16383)==0){'''
assert old_hook in g2
g2 = g2.replace(old_hook, new_hook, 1)

old_sp = '''   if(N>=50&&!BEST.p.empty()){
    const double f=.949;
    for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j+=2)
     splice(cur,stash[(ns-1-j)%64],TL*f,153,1.);
   }'''
new_sp = '''   if(N>=50&&!BEST.p.empty()){
    const double f=.952;
    for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j++)
     splice(cur,stash[(ns-1-j)%64],TL*f,153,1.);
   }'''
assert old_sp in g2
g2 = g2.replace(old_sp, new_sp, 1)

g2 = g2.replace('const int nOps=N>=30?5:4;', 'const int nOps=N>=30?2:1;', 1)
old_mb = '''    if(op==0)frontierSearch(cur,rng,7,1+rng.range(5),cw,maomStop);
    else if(op==1)mergeChains(cur,rng,0,N,cw);
    else if(op==2)assignFragments(cur,rng,1+rng.range(4),cw);
    else if(op==3){
     int K=(N<=250&&(it&8))?6:((it&4)?5:4);
     reinsertK(cur,rng,K,cw,maomStop);
    }

    else{
     int m=tightM?7+rng.range(7):10+rng.range(9);
     int n=min(N,m*(1+rng.range(tightM?3:6)));
     int l=rng.range(N-n+1);
     diagram(cur,rng,l,l+n,m,64,maomStop,cw);
    }'''
new_mb = '''    if(op==0){
     int K=(N<=250&&(it&2))?6:((it&1)?5:4);
     reinsertK(cur,rng,K,cw,maomStop);
    }else{
     int m=tightM?8+rng.range(7):11+rng.range(9);
     int n=min(N,m*(1+rng.range(tightM?3:6)));
     int l=rng.range(N-n+1);
     diagram(cur,rng,l,l+n,m,128,maomStop,cw);
    }'''
assert old_mb in g2
g2 = g2.replace(old_mb, new_mb, 1)
Path('research/experiments/v31/v31_g2.cpp').write_text(g2)

# G3 = G2 + consensusDiagram (Shared-Chain Contraction Beam Search over BEST & stash)
g3 = g2
cd_fn = '''
// Contract maximal shared directed chains between s and D, then run exact-cost/gain/risk/prec/window
// beam search over a window of m consecutive consensus chains.
static bool consensusDiagram(State&s,const State&D,RNG&rng,int maxM,int W,double stop,double costWeight=1.0){
 using U64=uint64_t;
 if(N<6||D.p.size()!=(size_t)N||elapsed()>=stop)return false;
 int nextD[505];
 for(int i=0;i<N;i++)nextD[D.p[i]]=(i+1<N)?D.p[i+1]:-1;
 int cuts[505],nc=0;
 cuts[nc++]=0;
 for(int i=1;i<N;i++)if(nextD[s.p[i-1]]!=s.p[i])cuts[nc++]=i;
 cuts[nc++]=N;
 int C=nc-1;
 if(C<3)return false;
 int m=min({C,maxM,24});
 int c0=rng.range(C-m+1);
 int L=cuts[c0],R=cuts[c0+m];
 const U64 all=(1ULL<<m)-1;
 auto edge=[&](int i,int j){
  return sv(s.at(i),s.at(j))*s.invQG-.002*rv(s.at(i),s.at(j));
 };
 int p[25],id[505];
 for(int i=0;i<=m;i++)p[i]=cuts[c0+i];
 struct Unit{int n,l,r;U64 need;ll o,w;};
 Unit a[24];
 double arc[25][24],leave[24],cross[24][24];
 const double cwB=costWeight*INV_B;
 for(int i=0;i<m;i++){
  int st=p[i],en=p[i+1];
  Unit&u=a[i];
  u={en-st,L,R-(en-st),0,s.PO[en]-s.PO[st],s.PP[en]-s.PP[st]};
  for(int k=st;k<en;k++){
   int x=s.p[k];
   id[k]=i;
   u.l=max(u.l,LOA[x]-(k-st));
   u.r=min(u.r,HIA[x]-(k-st));
   for(int e=pOff[x];e<pOff[x+1];e++){
    int y=pAdj[e],py=s.pos[y];
    if(py>=L&&py<st)u.need|=1ULL<<id[py];
   }
  }
  for(int j=0;j<=m;j++)arc[j][i]=edge(j==m?L-1:p[j+1]-1,st)-edge(st-1,st);
  leave[i]=edge(en-1,R)-edge(R-1,R);
  for(int j=0;j<i;j++)cross[i][j]=(double(u.o)*a[j].w-double(a[j].o)*u.w)*cwB;
 }
 struct Node{U64 mask;double score;int at,last,prev;};
 vector<Node>layer((m+1)*W),pool;
 pool.reserve(m*W);
 layer[0]={0,0,L,m,-1};
 int H=1;while(H<4*m*W)H*=2;
 vector<int>tab(H,-1);
 int count=1;
 for(int h=0;h<m;h++){
  if((h&3)==0&&elapsed()>=stop)return false;
  pool.clear();fill(tab.begin(),tab.end(),-1);
  for(int b=0;b<count;b++){
   auto f=layer[h*W+b];
   U64 rest=all^f.mask;
   for(U64 t=rest;t;t&=t-1){
    int i=__builtin_ctzll(t);
    auto&u=a[i];
    if((rest&u.need)||f.at<u.l||f.at>u.r)continue;
    double q=f.score+arc[f.last][i];
    for(U64 x=rest&((1ULL<<i)-1);x;x&=x-1)q-=cross[i][__builtin_ctzll(x)];
    if(h+1==m)q+=leave[i];
    Node z{f.mask|(1ULL<<i),q,f.at+u.n,i,b};
    U64 k=z.mask*11995408973635179863ULL+i*10150724397891781847ULL;
    int slot=(k^(k>>32))&(H-1);
    while(tab[slot]>=0){
     Node&old=pool[tab[slot]];
     if(old.mask==z.mask&&old.last==i){if(q>old.score)old=z;break;}
     slot=(slot+1)&(H-1);
    }
    if(tab[slot]<0){tab[slot]=int(pool.size());pool.push_back(z);}
   }
  }
  if(pool.empty())return false;
  count=min(W,int(pool.size()));
  auto cmp=[](const Node&x,const Node&y){return x.score>y.score;};
  if((int)pool.size()>W)nth_element(pool.begin(),pool.begin()+W,pool.end(),cmp);
  if(h+1==m)sort(pool.begin(),pool.begin()+count,cmp);
  copy_n(pool.begin(),count,layer.begin()+(h+1)*W);
 }
 for(int b=0;b<count&&layer[m*W+b].score>1e-12;b++){
  auto path=s.p;
  int k=b;
  for(int h=m;h;h--){
   auto&z=layer[h*W+k];int i=z.last;
   copy(s.p.begin()+p[i],s.p.begin()+p[i+1],path.begin()+z.at-a[i].n);
   k=z.prev;
  }
  double f=s.F();
  considerRoute(s,path);
  if(s.F()>f)return true;
 }
 return false;
}
'''
anchor_cd = 'static void mergeChains('
assert anchor_cd in g3
g3 = g3.replace(anchor_cd, cd_fn + anchor_cd, 1)

# Call consensusDiagram right after splice in post-SA (between 0.952 and 0.968, before chart/MAOM)
old_post_chart = '''   while(!BEST.p.empty()&&elapsed()<TL*until){
    int x=chart(cur,rng,len,cap,loops?2+rng.range(3):skip,TL*until,1.);
    if(x<0)break;
    loops++;
   }'''
new_post_chart = '''   if(N>=50&&!BEST.p.empty()&&ns>0){
    const double cdStop=TL*.964;
    for(int it=0;elapsed()<cdStop;it++){
     const State&D=stash[(ns-1-(it%min(ns,64)))%64];
     int maxM=12+rng.range(7);
     consensusDiagram(cur,D,rng,maxM,128,cdStop,1.0);
    }
   }
   while(!BEST.p.empty()&&elapsed()<TL*until){
    int x=chart(cur,rng,len,cap,loops?2+rng.range(3):skip,TL*until,1.);
    if(x<0)break;
    loops++;
   }'''
assert old_post_chart in g3
g3 = g3.replace(old_post_chart, new_post_chart, 1)
Path('research/experiments/v31/v31_g3.cpp').write_text(g3)

print("Built v31_g1, g2, g3")
