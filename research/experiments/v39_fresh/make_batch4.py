src = open('research/sources/former_names/solver_v38_original.cpp').read()

def apply_c2(code, lay=11):
    res = code.replace('layers=7;recovery=2.18;', f'layers={lay};recovery=2.18;', 1)
    assert res != code
    return res

def apply_c4(code, cut=0.90):
    res = code.replace('double cutoff=.82;', f'double cutoff={cut};', 1)
    assert res != code
    return res

def apply_c5(code, mode_val=1):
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
    assert old_braid in code
    res = code.replace(old_braid, new_braid, 1)
    res = res.replace('braid(s,rng,m,width,bias)', 'braid(s,rng,m,width,bias,price)', 1)
    if mode_val != 1:
        res = res.replace('const int mode=1,width=4,bias=6;', f'const int mode={mode_val},width=4,bias=6;', 1)
    return res

def apply_c6(code, maxP=2, fMin=0.58, fMax=0.85, wait=0.095, boost=0.55, capAdj=1.0, liberate=False):
    res = code.replace('double nextMerge=.625;', 'double nextMerge=.625,lastBestF=-1e100,lastBestFrac=0.0;\n int pulses=0;', 1)
    extra_lib = ''
    if liberate:
        extra_lib = 'recent.count=recent.slot=0;fill_n(coalFwd,N,1);fill_n(coalBwd,N,1);if(!BEST.p.empty())net.saveElite(BEST);'
    old_tick = '   double frac=(t-start)*invDur;fraction=frac;'
    new_tick = f'''   double frac=(t-start)*invDur;fraction=frac;
   if(mainPass&&shortlist){{
    if(BEST_F>lastBestF+1e-7){{lastBestF=BEST_F;lastBestFrac=frac;}}
    else if(pulses<{maxP}&&frac>={fMin}&&frac<={fMax}&&frac-lastBestFrac>={wait}){{
     adj=min({capAdj},adj+{boost});ema=-1;lastBestFrac=frac;pulses++;{extra_lib}
    }}
   }}'''
    assert old_tick in res
    return res.replace(old_tick, new_tick, 1)

def add_trellis_elite(code):
    res = code.replace('static constexpr int M=3841,H=8192,K=12288,J=4096;', 'static constexpr int M=3968,H=8192,K=12288,J=4096;', 1)
    res = res.replace('if(frac<next||n>=size||n>=M-1)return;', 'if(frac<next||n>=size||n>=M-65)return;', 1)
    res = res.replace('void save(const State&s,double frac){', 'void saveElite(const State&s){if(n<M-1)copy_n(s.p.data(),N,p[n++]);}\n void save(const State&s,double frac){', 1)
    return res

# d1_comb4: clean combination of c2 + c4 + c5 + c6
d1 = apply_c6(apply_c5(apply_c4(apply_c2(src, 11), 0.90), 1))
open('research/experiments/v39_fresh/d1_comb4.cpp', 'w').write(d1)

# d2_comb4_liberate: d1 + basin liberation (clear recent + coal + saveElite + 3 pulses [0.48..0.88] wait 0.08 boost 0.65 cap 1.2)
d2 = apply_c6(apply_c5(apply_c4(apply_c2(add_trellis_elite(src), 11), 0.90), 1),
              maxP=3, fMin=0.48, fMax=0.88, wait=0.08, boost=0.65, capAdj=1.2, liberate=True)
open('research/experiments/v39_fresh/d2_comb4_liberate.cpp', 'w').write(d2)

# d3_comb4_deep15: d1 with layers=15
d3 = apply_c6(apply_c5(apply_c4(apply_c2(src, 15), 0.90), 1))
open('research/experiments/v39_fresh/d3_comb4_deep15.cpp', 'w').write(d3)

# d4_comb4_braid2: d1 with mode=2 + GRate=128
d4 = apply_c6(apply_c5(apply_c4(apply_c2(src, 11), 0.90), 2)).replace('const int chance=8, GRate=256;', 'const int chance=8, GRate=128;', 1)
open('research/experiments/v39_fresh/d4_comb4_braid2.cpp', 'w').write(d4)

# d5_comb4_cut92: d1 with cutoff=0.92 + c1_dual_cut
d5 = apply_c6(apply_c5(apply_c4(apply_c2(src, 11), 0.92), 1))
old_cut = ''' int g=-1;double low=1e5;
 for(int k:cuts)if(k&&k<N){
  int x=s.p[k-1],y=s.p[k];
  uint32_t e=junction[x][y];
  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001);
  if(z<low)g=k,low=z;
 }'''
new_cut = ''' int g=-1;double high=-1e5;
 for(int k:cuts)if(k&&k<N){
  int x=s.p[k-1],y=s.p[k];
  uint32_t e=junction[x][y];
  double z=res[x]+bid[y]-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);
  if(z>high)g=k,high=z;
 }'''
assert old_cut in d5
d5 = d5.replace(old_cut, new_cut, 1)
open('research/experiments/v39_fresh/d5_comb4_cut92.cpp', 'w').write(d5)

# d6_comb4_coal28: d1 with coalition max length 28 + save BEST to Trellis on big improvements
d6 = apply_c6(apply_c5(apply_c4(apply_c2(add_trellis_elite(src), 11), 0.90), 1))
d6 = d6.replace('i-start+1>=16||!rng.range(16)', 'i-start+1>=28||!rng.range(24)', 1)
open('research/experiments/v39_fresh/d6_comb4_coal28.cpp', 'w').write(d6)

print("Generated all 6 Batch 4 arms successfully.")
