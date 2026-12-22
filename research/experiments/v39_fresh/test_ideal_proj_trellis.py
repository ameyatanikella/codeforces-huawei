#!/usr/bin/env python3
"""Offline test of Order-Ideal Projected Trellis (Pi_B(A)) on top of v38_original's post-Trellis state."""
import os, subprocess, concurrent.futures

BASE = open("research/sources/former_names/solver_v38_original.cpp").read()

# Add solveProjected() right inside struct Trellis, called right after normal post-anneal net.solve(cur, ...)
# so we measure PURE incremental gain OVER standard Trellis!
proj_method = """
 void solveProjected(State&s,double stop,int nSlices,int maxSnaps=1200,int phaseShift=0){
  if(n<=0||N<20)return;
  int stride=max(1,n/maxSnaps);
  static int16_t proj[M][505];
  static int sliceOf[505], startPos[65], curPos[65];
  int m=min(nSlices, max(2, N/12));
  for(int i=0;i<=m;i++){
   int pos=(i==0)?0:(i==m)?N:min(N-1, max(1, (i*N + phaseShift*N/(2*m))/m));
   startPos[i]=pos;
  }
  // Ensure strictly increasing slice starts
  int nm=0;
  static int cuts[65];
  cuts[nm++]=0;
  for(int i=1;i<m;i++)if(startPos[i]>cuts[nm-1]&&startPos[i]<N)cuts[nm++]=startPos[i];
  cuts[nm++]=N;
  m=nm-1;
  for(int sl=0;sl<m;sl++)for(int k=cuts[sl];k<cuts[sl+1];k++)sliceOf[s.p[k]]=sl;

  int r=0;
  for(int j=0;j<n&&r<M-1;j+=stride){
   for(int sl=0;sl<m;sl++)curPos[sl]=cuts[sl];
   const int16_t* row=p[j];
   int16_t* dst=proj[r];
   for(int k=0;k<N;k++){
    int v=row[k];
    dst[curPos[sliceOf[v]]++]=v;
   }
   r++;
  }
  copy_n(s.p.data(),N,proj[r++]);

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
    int v=proj[j][k];bits[j]^=key[v];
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
};
"""

code = BASE.replace("};\n\nstatic Trellis net;", proj_method + "\nstatic Trellis net;", 1)
assert proj_method in code

old_post = """   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    static Band w;
    w.apply(cur,rng,TL*.98);
   }"""
new_post = """   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    double f0=cur.F();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    double f1=cur.F();
    double t1=elapsed();
    // Run Order-Ideal Projected Trellis on top of standard Trellis!
    if(net.n){
     net.solveProjected(cur,t1+0.15,4,1500,0);
     net.solveProjected(cur,t1+0.30,8,1500,0);
     net.solveProjected(cur,t1+0.45,8,1500,1);
     net.solveProjected(cur,t1+0.60,16,1500,0);
    }
    double f2=cur.F();
    double dt_proj=elapsed()-t1;
    // Also check if Band still gains after Projected Trellis
    static Band w;
    w.apply(cur,rng,TL*.98+dt_proj);
    double f3=cur.F();
    fprintf(stderr,"PROJ base=%.6f stdTre=+%.6f projTre=+%.6f (dt=%.3fs) band=+%.6f\\n",
            f0, f1-f0, f2-f1, dt_proj, f3-f2);
   }"""
assert old_post in code
code = code.replace(old_post, new_post, 1)

fn = "research/experiments/v39_fresh/test_ideal_proj.cpp"
bn = "research/experiments/v39_fresh/test_ideal_proj"
open(fn, "w").write(code)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", fn, "-o", bn])

cases = sorted(f for f in os.listdir("bin/cf_local/cases/v39_dev1") if f.endswith(".in"))
def run1(fn):
    p = os.path.join("bin/cf_local/cases/v39_dev1", fn)
    env = os.environ.copy(); env["ROUTE_TL"] = "2.0"
    r = subprocess.run([bn], stdin=open(p), stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, env=env, text=True)
    return fn, r.stderr.strip()

with concurrent.futures.ThreadPoolExecutor(max_workers=6) as ex:
    tot_std = tot_proj = tot_band = 0.0
    n_proj = 0
    for fn, err in ex.map(run1, cases):
        print(f"{fn:18s} {err}")
        if "projTre=+" in err:
            s = float(err.split("stdTre=+")[1].split()[0])
            pr = float(err.split("projTre=+")[1].split()[0])
            bd = float(err.split("band=+")[1].split()[0])
            tot_std += s; tot_proj += pr; tot_band += bd
            if pr > 1e-9: n_proj += 1
    print(f"SUM(log): stdTre=+{tot_std:.6f}  projTre=+{tot_proj:.6f} ({n_proj} cases!)  band=+{tot_band:.6f}")
