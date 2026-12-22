src = open('research/sources/former_names/solver_v38_original.cpp').read()

def make_fast_trellis(code, M=16385, size=16300, H=65536, Hbits=16, K=32768, J=16384, Jbits=14, start=0.18, mwin=4500, cutoff=0.86, altBand=False):
    old_tr = '''struct Trellis{
 using U64=uint64_t;
 static constexpr int M=3841,H=8192,K=12288,J=4096;
 struct Arc{short v,prev;};
 struct Front{int tail,next;double score;};
 struct Set{U64 key;int head;ll tokens;U64 sig;};
 struct Map{
  Set cells[M+1];int count=0;
  int row[H]={};
  int16_t first[4][J],next[4][M+1];
  void init(){count=0;memset(row,0,sizeof(row));memset(first,0,sizeof first);}
  int slot(U64 x){
   unsigned g=(x*0x9e3779b97f4a7c15ull)>>(64-13);
   while(row[g]&&cells[row[g]].key!=x)g=(g+1)&(H-1);
   return g;
  }
  int add(U64 x,U64 sig=0){
   int&i=row[slot(x)];
   if(!i){
    i=++count;cells[i]={x,-1,0,sig};
    for(int b=0;b<4;b++){
     auto &w=first[b][(sig>>(b*12))&(J-1)];
     next[b][i]=w;w=i;
    }
   }
   return i;
  }
 } tables[2];
 Front line[2][K];
 Arc choice[505][K];
 int16_t p[M][505];
 U64 key[512],bits[M],tag[505],trace[M];
 // For a one-element difference, one of four hashes is invariant.
 // Its bucket generates all possible arrivals for that element's
 // group. The full signature checks them before the DP relaxation.
 int n=0;
 int size=3840;
 double start=0.283,next=start;

 Trellis(){RNG r(93979);
  for(int z=0;z<512;z++){
   key[z]=(r.next()&~511ull)|z;
   if(z<505)tag[z]=r.next()&~(U64(J-1)<<((z&3)*12));
  }
 }
 void save(const State&s,double frac){
  if(frac<next||n>=size||n>=M-1)return;
  copy_n(s.p.data(),N,p[n++]);
  next+=(.985-start)/size;
 }
 void solve(State&s,double stop,int offset=0){
  copy_n(s.p.data(),N,p[n]);int r=n+1-offset;
  fill_n(bits,r,0);fill_n(trace,r,0);
  Map*x=tables,*y=tables+1;
  Front*u=line[0],*v=line[1];x->init();
  x->cells[x->add(0)].head=0;u[0]={N,-1,0};
  double slope=s.invQG*.001;
  double best=1e-12;int end=-1,idx=-1;
  double carry=0;
  auto w=[&](int a,int b){uint32_t h=junction[a][b];return (h&524287)*slope-(h>>19)*.000002;};
  int by[M];
  for(int k=0;k<N;k++){
   if(!(k&3)&&elapsed()>stop)break;
   y->init();
   for(int j=0;j<r;j++){
    int v=p[j+offset][k];bits[j]^=key[v];
    trace[j]^=tag[v];by[j]=y->add(bits[j],trace[j]);
   }

   int q=0;
   int ref=s.p[k],prior=k?s.p[k-1]:N;
   carry+=w(prior,ref)-s.PO[k]*PIN[ref]*INV_B;
   for(int h=1;h<=x->count;h++){
    Set&from=x->cells[h];if(from.head<0)continue;

    for(int b=0;b<4;b++)for(int t=y->first[b][(from.sig>>(12*b))&(J-1)];t;t=y->next[b][t]){

     U64 diff=from.key^y->cells[t].key;int z=diff&511;
     if((z&3)!=b||z>=N||diff!=key[z]||lo[z]>k||hi[z]<k)continue;
     double val=-1e30;int arg=0;
     for(int i=from.head;i>=0;i=u[i].next){
      double f=u[i].score+w(u[i].tail,z);
      if(f>val)val=f,arg=i;
     }
     val-=from.tokens*PIN[z]*INV_B;
     Set&to=y->cells[t];to.tokens=from.tokens+O[z];
     if(q>=K)continue;
     choice[k][q]={(short)z,(short)arg};v[q]={z,to.head,val};to.head=q;
     if(t==by[r-1]){
      int last=k+1<N?s.p[k+1]:N;
      double f=val-carry+w(z,last)-w(ref,last);
      if(f>best)best=f,end=k,idx=q;
     }
     ++q;
    }
   }
   if(!q)break;
   swap(u,v);swap(x,y);
  }
  if(end<0)return;
  auto ans=s.p;
  for(int k=end;k>=0;k--){auto a=choice[k][idx];idx=a.prev;ans[k]=a.v;}
  if(validOrder(ans)&&fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s);
 }
};'''

    new_tr = f'''struct Trellis{{
 using U64=uint64_t;
 static constexpr int M={M},H={H},K={K},J={J};
 struct Arc{{short v;uint16_t prev;}};
 struct Front{{int tail,next;double score;}};
 struct Set{{U64 key;int head;ll tokens;U64 sig;}};
 struct Map{{
  Set cells[M+1];int count=0;
  int row[H]={{}};
  uint16_t first[4][J],next[4][M+1];
  void init(){{count=0;memset(row,0,sizeof(row));memset(first,0,sizeof first);}}
  int slot(U64 x){{
   unsigned g=(x*0x9e3779b97f4a7c15ull)>>(64-{Hbits});
   while(row[g]&&cells[row[g]].key!=x)g=(g+1)&(H-1);
   return g;
  }}
  int add(U64 x,U64 sig=0){{
   int&i=row[slot(x)];
   if(!i){{
    i=++count;cells[i]={{x,-1,0,sig}};
    for(int b=0;b<4;b++){{
     auto &w=first[b][(sig>>(b*{Jbits}))&(J-1)];
     next[b][i]=w;w=(uint16_t)i;
    }}
   }}
   return i;
  }}
 }} tables[2];
 Front line[2][K];
 Arc choice[505][K];
 // Transposed layout p[pos][snap] -> contiguous sequential streaming in solve()!
 int16_t p[505][M];
 U64 key[512],bits[M],tag[505],trace[M];
 int n=0;
 int size={size};
 double start={start},next=start;
 long lastAcc=-1;

 Trellis(){{RNG r(93979);
  for(int z=0;z<512;z++){{
   key[z]=(r.next()&~511ull)|z;
   if(z<505)tag[z]=r.next()&~(U64(J-1)<<((z&3)*{Jbits}));
  }}
 }}
 void putAt(int idx,const State&s){{
  for(int k=0;k<N;++k)p[k][idx]=(int16_t)s.p[k];
 }}
 void save(const State&s,double frac,long acc=-1){{
  if(frac<next||n>=size||n>=M-65)return;
  if(acc>=0&&acc==lastAcc)return;
  putAt(n++,s);
  lastAcc=acc;
  next+=(.985-start)/size;
 }}
 void saveElite(const State&s){{
  if(n<M-1)putAt(n++,s);
 }}
 bool solve(State&s,double stop,int offset=0,double cPrice=1.0){{
  putAt(n,s);int r=n+1-offset;
  fill_n(bits,r,0);fill_n(trace,r,0);
  Map*x=tables,*y=tables+1;
  Front*u=line[0],*v=line[1];x->init();
  x->cells[x->add(0)].head=0;u[0]={{N,-1,0}};
  double slope=s.invQG*.001,cw=cPrice*INV_B;
  double best=1e-12;int end=-1,idx=-1;
  double carry=0;
  auto w=[&](int a,int b){{uint32_t h=junction[a][b];return (h&524287)*slope-(h>>19)*.000002;}};
  static int by[M];
  for(int k=0;k<N;k++){{
   if(!(k&3)&&elapsed()>stop)break;
   y->init();
   const int16_t*pk=p[k]+offset;
   for(int j=0;j<r;j++){{
    int vj=pk[j];bits[j]^=key[vj];
    trace[j]^=tag[vj];by[j]=y->add(bits[j],trace[j]);
   }}
   int q=0;
   int ref=s.p[k],prior=k?s.p[k-1]:N;
   carry+=w(prior,ref)-s.PO[k]*PIN[ref]*cw;
   for(int h=1;h<=x->count;h++){{
    Set&from=x->cells[h];if(from.head<0)continue;
    for(int b=0;b<4;b++)for(int t=y->first[b][(from.sig>>({Jbits}*b))&(J-1)];t;t=y->next[b][t]){{
     U64 diff=from.key^y->cells[t].key;int z=diff&511;
     if((z&3)!=b||z>=N||diff!=key[z]||lo[z]>k||hi[z]<k)continue;
     double val=-1e30;int arg=0;
     for(int i=from.head;i>=0;i=u[i].next){{
      double f=u[i].score+w(u[i].tail,z);
      if(f>val)val=f,arg=i;
     }}
     val-=from.tokens*PIN[z]*cw;
     Set&to=y->cells[t];to.tokens=from.tokens+O[z];
     if(q>=K)continue;
     choice[k][q]={{(short)z,(uint16_t)arg}};v[q]={{z,to.head,val}};to.head=q;
     if(t==by[r-1]){{
      int last=k+1<N?s.p[k+1]:N;
      double f=val-carry+w(z,last)-w(ref,last);
      if(f>best)best=f,end=k,idx=q;
     }}
     ++q;
    }}
   }}
   if(!q)break;
   swap(u,v);swap(x,y);
  }}
  if(end<0)return false;
  auto ans=s.p;
  for(int k=end;k>=0;k--){{auto a=choice[k][idx];idx=a.prev;ans[k]=a.v;}}
  if(!validOrder(ans))return false;
  ll fc=fullCost(ans);
  if(fc>B){{
   if(cPrice==1.0&&elapsed()<stop-0.01)return solve(s,stop,offset,1.5);
   return false;
  }}
  if(scoreF(ans)>s.F()+1e-12){{s.init(ans);offerBest(s);return true;}}
  return false;
 }}
}};'''

    assert old_tr in code
    res = code.replace(old_tr, new_tr, 1)
    # Save every 64 iters with dedup
    res = res.replace('  if((iters&255)==0){', '  if(mainPass&&shortlist&&(iters&63)==0&&iters>0)net.save(s,fraction,accepted);\n  if((iters&255)==0){', 1)
    res = res.replace('   if(mainPass&&shortlist)net.save(s,frac);', '', 1)
    res = res.replace('net.solve(b,deadline,max(0,net.n-960));', f'net.solve(b,deadline,max(0,net.n-{mwin}));', 1)
    res = res.replace('double cutoff=.82;', f'double cutoff={cutoff};', 1)

    old_p = '''    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    static Band w;
    w.apply(cur,rng,TL*.98);'''
    if altBand:
        new_p = '''    double tm=elapsed();
    if(net.n){
     double tStop=min(TL*.94,tm+TL*0.075);
     if(net.solve(cur,tStop)){net.saveElite(cur);if(elapsed()<tStop)net.solve(cur,tStop);}
    }
    static Band w;
    while(elapsed()<TL*.982){
     double fPre=BEST_F;
     double bStop=min(TL*.982,elapsed()+TL*0.03);
     for(int bs=0;bs<12&&elapsed()<bStop;++bs){
      auto [l,r]=w.select(cur,rng);
      w.scan(cur,rng,l,r,rng.range(2),bStop);
     }
     if(BEST_F>fPre+1e-12&&net.n&&elapsed()<TL*.982){
      cur=BEST;net.saveElite(cur);
      net.solve(cur,min(TL*.985,elapsed()+TL*0.035));
     }
    }'''
    else:
        new_p = '''    double tm=elapsed();
    if(net.n){
     double tStop=min(TL*.945,tm+TL*0.08);
     if(net.solve(cur,tStop)&&elapsed()<tStop)net.solve(cur,tStop);
    }
    static Band w;
    double fPreB=BEST_F;
    w.apply(cur,rng,TL*.976);
    if(BEST_F>fPreB+1e-12&&net.n&&elapsed()<TL*.988){
     cur=BEST;
     net.solve(cur,TL*.988);
    }'''
    assert old_p in res
    res = res.replace(old_p, new_p, 1)
    return res

g1 = make_fast_trellis(src, M=16385, size=16300, H=65536, Hbits=16, K=32768, J=16384, Jbits=14, start=0.18, mwin=4500, cutoff=0.86, altBand=False)
open('research/experiments/v39_fresh/g1_tre16k_fast.cpp', 'w').write(g1)

g2 = make_fast_trellis(src, M=24577, size=24400, H=65536, Hbits=16, K=48000, J=16384, Jbits=14, start=0.15, mwin=6000, cutoff=0.86, altBand=False)
open('research/experiments/v39_fresh/g2_tre24k_fast.cpp', 'w').write(g2)

g3 = make_fast_trellis(src, M=24577, size=24400, H=65536, Hbits=16, K=48000, J=16384, Jbits=14, start=0.15, mwin=6000, cutoff=0.87, altBand=True)
open('research/experiments/v39_fresh/g3_tre24k_alt.cpp', 'w').write(g3)

# g4: g3 + single deterministic thermal wave at frac=0.66
g4 = g3
g4 = g4.replace('double nextMerge=.625;', 'double nextMerge=.625;\n bool didWave=false;', 1)
g4 = g4.replace('   double frac=(t-start)*invDur;fraction=frac;',
'''   double frac=(t-start)*invDur;fraction=frac;
   if(mainPass&&shortlist&&!didWave&&frac>=0.66){
    didWave=true;
    if(!BEST.p.empty())net.saveElite(BEST);
    adj=min(1.15,adj+0.60);ema=-1;
    recent.count=recent.slot=0;fill_n(coalFwd,N,1);fill_n(coalBwd,N,1);
   }''', 1)
open('research/experiments/v39_fresh/g4_tre24k_wave.cpp', 'w').write(g4)

# g5: g4 + layers=11 + curT FP-div elimination + braid_coal
g5 = g4
g5 = g5.replace('layers=7;recovery=2.18;', 'layers=11;recovery=2.18;', 1)
g5 = g5.replace('static inline bool fan(const State&s,RNG&r,Move&m,double invT,double price,double slack,double&carry){',
                'static inline bool fan(const State&s,RNG&r,Move&m,double th,double price,double slack,double&carry){', 1)
g5 = g5.replace('double th=1/invT,best=0;', 'double best=0;', 1)
g5 = g5.replace('double invT=1.0/T0,adj=0.0;', 'double curT=T0,invT=1.0/T0,adj=0.0;\n extension=recovery*curT;', 1)
g5 = g5.replace('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));\n  }\n  extension=recovery/invT;',
                '   curT=T0*pow(Tend/T0,frac)*exp(adj);invT=1.0/curT;\n   extension=recovery*curT;\n  }', 1)
g5 = g5.replace('if(!fan(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;',
                'if(!fan(s,rng,m,curT,price,pressure*min(10,win.total),carry))continue;', 1)
g5 = g5.replace('double coin=carry>=0?carry:coins[rng.next()&4095]/invT;',
                'double coin=carry>=0?carry:coins[rng.next()&4095]*curT;', 1)
g5 = g5.replace('if(d<0&&d+(carry>=0?carry:coins[rng.next()&4095]/invT)<=0)continue;',
                'if(d<0&&d+(carry>=0?carry:coins[rng.next()&4095]*curT)<=0)continue;', 1)
old_braid = '''static inline bool braid(const State&s,RNG&r,Move&m,int width,int bias){
 int u=r.range(N),x=s.pos[u]+1;
 if(!xc[u]||x>=N)return false;
 int y=s.pos[crossed[u][r.range(1+r.range(xc[u]))]];
 if(x>y)swap(x,y);
 if(!x||x+1>=y)return false;
 int a=0,b=0,c=0,d=0;
 double best=-1e99;
 for(int j=0;j<scan;j++){
  uint64_t w=r.next();int i=1+int(((w>>32)*width)>>32);
  int k=(w&15)<(unsigned)bias?i:1+int(((w>>8&65535)*width)>>16);
  int A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k;
  if(!A||A<0||B>=C||D>=N)continue;
  int f=w&16?crossVal(s,A,C):crossVal(s,B,D);
  ll cost=(s.PO[D]-s.PO[B])*(s.PP[C]-s.PP[A])-(s.PP[D]-s.PP[B])*(s.PO[C]-s.PO[A]);
  double q=f-cost*edgeScale;
  if(q>best)best=q,a=A,b=B,c=C,d=D,m.dC=cost;
 }
 if(!a)return false;
 m.type=2;m.a=a;m.b=b;m.c=d-1;m.j=c;
 auto add=[&](int i,int j){
  int x=s.p[i-1],y=s.p[j-1],v=s.p[i],w=s.p[j];
  uint32_t l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);
  m.dGi+=int((t&131071)+(z&131071))-int((l&131071)+(h&131071));
  m.dEi+=int((t>>17)+(z>>17))-int((l>>17)+(h>>17));
 };
 add(a,c);add(b,d);return true;
}'''
new_braid = '''static inline bool braid(const State&s,RNG&r,Move&m,int width,int bias,double price){
 uint64_t rr=r.next();
 int u=r.range(N);
 if(int((rr>>56)&15)<activeP&&na)u=active[((rr>>16&65535)*na)>>16];
 else if(!(rr&3)&&BADN)u=BADA[((rr>>16&65535)*BADN)>>16];
 int x=s.pos[u]+1;
 if(!xc[u]||x>=N)return false;
 int y=s.pos[crossed[u][r.range(1+r.range(xc[u]))]];
 if(x>y)swap(x,y);
 if(!x||x+1>=y)return false;
 int a=-1,b=0,c=0,d=0;
 double best=-1e99,cScale=edgeScale*price;
 int cfX=coalFwd[s.p[x]],cbX=coalBwd[s.p[x-1]];
 int cfY=coalFwd[s.p[y]],cbY=coalBwd[s.p[y-1]];
 for(int j=0;j<4;j++){
  uint64_t w=r.next();
  bool back=(w&16)!=0;
  int i,k;
  if(j==0){i=back?cbX:cfX;k=back?cbY:cfY;}
  else{
   i=1+int(((w>>32)*width)>>32);
   k=(w&15)<(unsigned)bias?i:1+int(((w>>8&65535)*width)>>16);
  }
  int A=x-(back?i:0),C=y-(back?k:0),B=A+i,D=C+k;
  if(A<0||B>=C||D>N)continue;
  int f=back?(A?crossVal(s,A,C):merit[s.p[C-1]][s.p[0]]-merit[s.p[C-1]][s.p[C]]):
             (D<N?crossVal(s,B,D):merit[s.p[B-1]][s.p[N-1]]-merit[s.p[B-1]][s.p[B]]);
  ll cost=(s.PO[D]-s.PO[B])*(s.PP[C]-s.PP[A])-(s.PP[D]-s.PP[B])*(s.PO[C]-s.PO[A]);
  double q=f-cost*cScale;
  if(q>best)best=q,a=A,b=B,c=C,d=D,m.dC=cost;
 }
 if(a<0)return false;
 m.type=2;m.a=a;m.b=b;m.c=d-1;m.j=c;
 auto add=[&](int i,int j){
  int px=s.at(i-1),py=s.at(j-1),v=s.at(i),w=s.at(j);
  uint32_t l=sr(px,v),h=sr(py,w),t=sr(px,w),z=sr(py,v);
  m.dGi+=int((t&131071)+(z&131071))-int((l&131071)+(h&131071));
  m.dEi+=int((t>>17)+(z>>17))-int((l>>17)+(h>>17));
 };
 add(a,c);add(b,d);return true;
}'''
assert old_braid in g5
g5 = g5.replace(old_braid, new_braid, 1)
g5 = g5.replace('braid(s,rng,m,width,bias)', 'braid(s,rng,m,width,bias,price)', 1)
open('research/experiments/v39_fresh/g5_tre24k_wave_plus.cpp', 'w').write(g5)

print("Generated all 5 Batch 6 arms successfully.")
