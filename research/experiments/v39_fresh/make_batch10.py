#!/usr/bin/env python3
"""Generate Batch 10 stacked combinations (m1, m2, m3) for 100-case dev screen."""
import os, subprocess, sys

sys.path.insert(0, "research/experiments/v39_fresh")
from make_batch9 import make_exact_hb, BASE

OUT = "research/experiments/v39_fresh/batch10"
os.makedirs(OUT, exist_ok=True)

def add_cut92_post_tre(code):
    c = code.replace("double cutoff=.82;", "double cutoff=.92;", 1)
    assert c != code
    # Save Band improvements into net and run one quick post-Band Trellis if Band improved
    old_ba = """ void apply(State&s,RNG&rng,double stop){
  while(elapsed()<stop){
   auto [l,r]=select(s,rng);int a=r-l;
   scan(s,rng,l,l+a,rng.range(2),stop);
  }
 }"""
    new_ba = """ int apply(State&s,RNG&rng,double stop){
  int imps=0;
  while(elapsed()<stop){
   double bf=s.F();
   auto [l,r]=select(s,rng);int a=r-l;
   scan(s,rng,l,l+a,rng.range(2),stop);
   if(s.F()>bf+1e-12){imps++;if(net.n<Trellis::M-1)copy_n(s.p.data(),N,net.p[net.n++]);}
  }
  return imps;
 }"""
    assert old_ba in c
    c = c.replace(old_ba, new_ba, 1)
    old_post = """   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    static Band w;
    w.apply(cur,rng,TL*.98);
   }"""
    new_post = """   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.955,tm+TL*0.035));
    static Band w;
    int imps=w.apply(cur,rng,TL*.982);
    if(imps&&net.n&&elapsed()<TL*.986)net.solve(cur,TL*.99);
   }"""
    assert old_post in c
    c = c.replace(old_post, new_post, 1)
    return c

def add_strided_and_proj(code):
    c = code
    old_sig = "void solve(State&s,double stop,int offset=0){"
    new_sig = "void solve(State&s,double stop,int offset=0,int strideEarly=1,int denseTail=0){"
    assert old_sig in c
    c = c.replace(old_sig, new_sig, 1)
    old_prep_r = """  copy_n(s.p.data(),N,p[n]);int r=n+1-offset;
  fill_n(bits,r,0);fill_n(trace,r,0);"""
    new_prep_r = """  copy_n(s.p.data(),N,p[n]);
  static int sel[M];int r=0;
  int cut=denseTail>0?max(offset,n-denseTail):offset;
  for(int j=offset;j<cut;j+=strideEarly)sel[r++]=j;
  for(int j=cut;j<n;j++)sel[r++]=j;
  sel[r++]=n;
  fill_n(bits,r,0);fill_n(trace,r,0);"""
    assert old_prep_r in c
    c = c.replace(old_prep_r, new_prep_r, 1)
    c = c.replace("int v=p[j+offset][k];", "int v=p[sel[j]][k];", 1)
    c = c.replace("net.solve(b,deadline,max(0,net.n-960));", "net.solve(b,deadline,0,3,640);", 1)

    # Add compact solveProjected inside Trellis
    proj_fn = """
 void solveProjected(State&s,double stop,int nSlices,int maxSnaps=1200){
  if(n<=0||N<20||elapsed()>=stop)return;
  int stride=max(1,n/maxSnaps);
  static int16_t proj[M][505];
  static int sliceOf[505],cuts[33],curPos[33];
  int m=min(nSlices,max(2,N/12));
  int nm=0;cuts[nm++]=0;
  for(int i=1;i<m;i++){int pos=(i*N)/m;if(pos>cuts[nm-1]&&pos<N)cuts[nm++]=pos;}
  cuts[nm++]=N;m=nm-1;
  for(int sl=0;sl<m;sl++)for(int k=cuts[sl];k<cuts[sl+1];k++)sliceOf[s.p[k]]=sl;
  int r=0;
  for(int j=0;j<n&&r<M-1;j+=stride){
   for(int sl=0;sl<m;sl++)curPos[sl]=cuts[sl];
   const int16_t* row=p[j];int16_t* dst=proj[r];
   for(int k=0;k<N;k++){int v=row[k];dst[curPos[sliceOf[v]]++]=v;}
   r++;
  }
  copy_n(s.p.data(),N,proj[r++]);
  fill_n(bits,r,0);fill_n(trace,r,0);
  Map*x=tables,*y=tables+1;
  Front*u=line[0],*v=line[1];x->init();
  x->cells[x->add(0)].head=0;u[0]={N,-1,0};
  double slope=s.invQG*.001,best=1e-12,carry=0;int end=-1,idx=-1;
  auto w=[&](int a,int b){uint32_t h=junction[a][b];return (h&524287)*slope-(h>>19)*.000002;};
  int by[M];
  for(int k=0;k<N;k++){
   if(!(k&3)&&elapsed()>stop)break;
   y->init();
   for(int j=0;j<r;j++){int v=proj[j][k];bits[j]^=key[v];trace[j]^=tag[v];by[j]=y->add(bits[j],trace[j]);}
   int q=0,ref=s.p[k],prior=k?s.p[k-1]:N;
   carry+=w(prior,ref)-s.PO[k]*PIN[ref]*INV_B;
   for(int h=1;h<=x->count;h++){
    Set&from=x->cells[h];if(from.head<0)continue;
    for(int b=0;b<4;b++)for(int t=y->first[b][(from.sig>>(12*b))&(J-1)];t;t=y->next[b][t]){
     U64 diff=from.key^y->cells[t].key;int z=diff&511;
     if((z&3)!=b||z>=N||diff!=key[z]||lo[z]>k||hi[z]<k)continue;
     double val=-1e30;int arg=0;
     for(int i=from.head;i>=0;i=u[i].next){double f=u[i].score+w(u[i].tail,z);if(f>val)val=f,arg=i;}
     val-=from.tokens*PIN[z]*INV_B;
     Set&to=y->cells[t];to.tokens=from.tokens+O[z];
     if(q>=K)continue;
     choice[k][q]={(short)z,(short)arg};v[q]={z,to.head,val};to.head=q;
     if(t==by[r-1]){int last=k+1<N?s.p[k+1]:N;double f=val-carry+w(z,last)-w(ref,last);if(f>best)best=f,end=k,idx=q;}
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
};
"""
    assert "};\n\nstatic Trellis net;" in c
    c = c.replace("};\n\nstatic Trellis net;", proj_fn + "\nstatic Trellis net;", 1)
    c = c.replace(
        "if(net.n)net.solve(cur,min(TL*.955,tm+TL*0.035));",
        "if(net.n){net.solve(cur,min(TL*.950,tm+TL*0.030));net.solveProjected(cur,min(TL*.960,elapsed()+TL*0.008),6,1200);}",
        1
    )
    return c

def write_and_check(name, code):
    p = os.path.join(OUT, f"{name}.cpp")
    b = os.path.join(OUT, name)
    open(p, "w").write(code)
    r = subprocess.run(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", p, "-o", b],
                       capture_output=True, text=True)
    if r.returncode != 0:
        print(f"COMPILE FAILED {name}:\n{r.stderr}", file=sys.stderr)
        sys.exit(1)
    if r.stderr.strip():
        print(f"WARN {name}: {r.stderr.strip()[:300]}")
    outf = os.path.join(OUT, f"{name}_ex1.out")
    env = os.environ.copy(); env["ROUTE_TL"] = "0.5"
    subprocess.check_call([b], stdin=open("research/tests/ex/ex1.in"), stdout=open(outf, "w"), env=env)
    sc = subprocess.check_output(["bin/scorer", "research/tests/ex/ex1.in", outf], text=True)
    assert "valid: yes" in sc, f"ex1 invalid for {name}: {sc}"
    print(f"OK {name}")

m1 = add_cut92_post_tre(make_exact_hb(macro_prob=0, grate=256))
m2 = add_cut92_post_tre(make_exact_hb(macro_prob=6, grate=128))
m3 = add_strided_and_proj(m2)

write_and_check("m1_exact_cut92", m1)
write_and_check("m2_macro128_cut92", m2)
write_and_check("m3_macro128_strided_cut92", m3)
