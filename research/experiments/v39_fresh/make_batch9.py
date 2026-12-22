#!/usr/bin/env python3
"""Generate Batch 9 Exact/Macro HeatBath structural variants from solver_v38_original.cpp."""
import os, subprocess, sys

BASE = open("research/sources/former_names/solver_v38_original.cpp").read()
OUT = "research/experiments/v39_fresh/batch9"
os.makedirs(OUT, exist_ok=True)

def write_and_check(name, code):
    p = os.path.join(OUT, f"{name}.cpp")
    b = os.path.join(OUT, f"{name}")
    open(p, "w").write(code)
    r = subprocess.run(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", p, "-o", b],
                       capture_output=True, text=True)
    if r.returncode != 0:
        print(f"COMPILE FAILED {name}:\n{r.stderr}", file=sys.stderr)
        sys.exit(1)
    if r.stderr.strip():
        print(f"WARN {name}: {r.stderr.strip()[:300]}")
    if os.path.exists("research/tests/ex/ex1.in"):
        outf = os.path.join(OUT, f"{name}_ex1.out")
        env = os.environ.copy(); env["ROUTE_TL"] = "0.5"
        subprocess.check_call([b], stdin=open("research/tests/ex/ex1.in"), stdout=open(outf, "w"), env=env)
        sc = subprocess.check_output(["bin/scorer", "research/tests/ex/ex1.in", outf], text=True)
        assert "valid: yes" in sc, f"ex1 invalid for {name}: {sc}"
    print(f"OK {name}")

OLD_HB = """static bool heatBath(const State&s,RNG&r,Move&m,double invT,double price,double pressure,double&carry){
 int a=(BADN&&r.range(4)==0)?(s.pos[BADA[r.range(BADN)]]+1)%N:r.range(N);
 int len=min(N-a,r.range(16)<keepG?coalFwd[s.p[a]]:1+r.range(lenG));
 int b=a+len,x=s.p[a],y=s.p[b-1],lo0=0,hi0=N-len;
 for(int i=a;i<b;i++){
  int u=s.p[i];
  lo0=max(lo0,lo[u]-i+a);hi0=min(hi0,hi[u]-i+a);
  for(int v:pred[u])if(s.pos[v]<a)lo0=max(lo0,s.pos[v]+1);
  for(int v:succ[u])if(s.pos[v]>=b)hi0=min(hi0,s.pos[v]-len);
 }
 if(lo0>hi0)return false;
 int l=s.at(a-1),h=s.at(b);
 auto value=[&](int i,int j){uint32_t z=sr(i,j);return int(z&131071)*s.invQG*.001-int(z>>17)*2.e-6;};
 double alpha=price*INV_B*(s.PP[b]-s.PP[a]),beta0=price*INV_B*(s.PO[b]-s.PO[a]);
 double c0=value(l,x)+value(y,h)-value(l,h)-alpha*s.PO[a]+beta0*s.PP[a];
 unsigned mask=r.next()&65535;double T=therm/invT,ss=0;
 int pos=-1;double best=c0+T*baseNoise*shock[r.next()&65535]-min(2.e-3,pressure*8);
 for(int k=lo0;k<=hi0+len;k++){
  if((k>=a&&k<=b)||(k<a?k:k-len)<lo0||(k<a?k:k-len)>hi0)continue;
  int i=s.at(k-1),j=s.at(k);
  double z=value(i,x)+value(y,j)-value(i,j)-alpha*s.PO[k]+beta0*s.PP[k];
  double nx=shock[(mask+k)&65535]*T;
  if(z+nx>best)best=z+nx,pos=k,ss=nx;
 }
 if(pos<0)return false;
 m.a=min(a,pos);m.c=max(b,pos)-1;m.b=pos<a?a:b;deltaBlock(s,m);
 carry=max(0.,ss);return true;
}"""

OLD_HB_CALL = "if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;"

def make_exact_hb(macro_prob=0, grate=256, allow_soft_x=False):
    code = BASE
    # Pass WindowPenalty& win and bool soft to heatBath
    new_hb = f"""static bool heatBath(const State&s,const WindowPenalty&w,bool soft,RNG&r,Move&m,double invT,double price,double pressure,double&carry){{
 int a,len;
 if({macro_prob}>0&&BADN>=2&&int(r.range(16))<{macro_prob}){{
  int p1=(s.pos[BADA[r.range(BADN)]]+1)%N;
  int p2=(s.pos[BADA[r.range(BADN)]]+1)%N;
  if(p1>p2)swap(p1,p2);
  int d=p2-p1;
  if(d>=4&&d<=48){{a=p1;len=d;}}
  else{{a=p1;len=min(N-a,8+r.range(25));}}
 }}else{{
  a=(BADN&&r.range(4)==0)?(s.pos[BADA[r.range(BADN)]]+1)%N:r.range(N);
  len=min(N-a,r.range(16)<keepG?coalFwd[s.p[a]]:1+r.range(lenG));
 }}
 int b=a+len,x=s.p[a],y=s.p[b-1],lo0=0,hi0=N-len;
 for(int i=a;i<b;i++){{
  int u=s.p[i];
  lo0=max(lo0,lo[u]-i+a);hi0=min(hi0,hi[u]-i+a);
  for(int v:pred[u])if(s.pos[v]<a)lo0=max(lo0,s.pos[v]+1);
  for(int v:succ[u])if(s.pos[v]>=b)hi0=min(hi0,s.pos[v]-len);
 }}
 if(lo0>hi0)return false;
 int l=s.at(a-1),h=s.at(b);
 auto value=[&](int i,int j){{uint32_t z=sr(i,j);return int(z&131071)*s.invQG*.001-int(z>>17)*2.e-6;}};
 ll OX=s.PO[b]-s.PO[a],PX=s.PP[b]-s.PP[a];
 double alpha=price*INV_B*PX,beta0=price*INV_B*OX;
 int xOldPen=(soft&&!w.freeAll&&w.total)?(w.prefix[b]-w.prefix[a]):0;
 double c0=value(l,x)+value(y,h)-value(l,h)-alpha*s.PO[a]+beta0*s.PP[a];
 unsigned mask=r.next()&65535;double T=therm/invT,ss=0;
 int pos=-1;double best=c0+T*baseNoise*shock[r.next()&65535];
 const bool chkW=soft?!w.freeAll:true;
 // Scan left from a-1 down to lo0
 {{
  int interDiff=-xOldPen;
  for(int k=a-1;k>=lo0;k--){{
   if(chkW){{
    if(soft){{
     int v1=w.LOK[k]-len,v2=w.HIK[k]+len;
     int ww=v1>v2?v1:v2;
     if(ww>8)break;
     interDiff+=(ww>0?ww*w.weight[k]:0)-w.D[k];
    }}else{{
     int u=s.p[k];
     if(k+len>hi[u]||k+len<lo[u])break;
    }}
   }}
   ll dc=PX*(s.PO[k]-s.PO[a])-OX*(s.PP[k]-s.PP[a]);
   if(s.cost+dc>B)continue;
   int i=s.at(k-1),j=s.at(k);
   double z=value(i,x)+value(y,j)-value(i,j)-alpha*s.PO[k]+beta0*s.PP[k]-pressure*interDiff;
   double nx=shock[(mask+k)&65535]*T;
   if(z+nx>best)best=z+nx,pos=k,ss=nx;
  }}
 }}
 // Scan right from b+1 up to hi0+len
 {{
  int interDiff=-xOldPen;
  for(int k=b+1;k<=hi0+len;k++){{
   int q=k-1;
   if(chkW){{
    if(soft){{
     int v1=w.LOK[q]+len,v2=w.HIK[q]-len;
     int ww=v1>v2?v1:v2;
     if(ww>8)break;
     interDiff+=(ww>0?ww*w.weight[q]:0)-w.D[q];
    }}else{{
     int u=s.p[q];
     if(q-len<lo[u]||q-len>hi[u])break;
    }}
   }}
   ll dc=PX*(s.PO[k]-s.PO[a])-OX*(s.PP[k]-s.PP[a]);
   if(s.cost+dc>B)continue;
   int i=s.at(k-1),j=s.at(k);
   double z=value(i,x)+value(y,j)-value(i,j)-alpha*s.PO[k]+beta0*s.PP[k]-pressure*interDiff;
   double nx=shock[(mask+k)&65535]*T;
   if(z+nx>best)best=z+nx,pos=k,ss=nx;
  }}
 }}
 if(pos<0)return false;
 m.a=min(a,pos);m.c=max(b,pos)-1;m.b=pos<a?a:b;deltaBlock(s,m);
 carry=max(0.,ss);return true;
}}"""
    assert OLD_HB in code
    code = code.replace(OLD_HB, new_hb, 1)
    assert OLD_HB_CALL in code
    code = code.replace(OLD_HB_CALL, "if(!heatBath(s,win,soft,rng,m,invT,price,soft?pressure:0,carry))continue;", 1)
    if grate != 256:
        code = code.replace("const int chance=8, GRate=256;", f"const int chance=8, GRate={grate};", 1)
    return code

if __name__ == "__main__":
    write_and_check("k1_exact_hb", make_exact_hb(macro_prob=0, grate=256))
    write_and_check("k2_exact_hb_128", make_exact_hb(macro_prob=0, grate=128))
    write_and_check("k3_macro_hb_256", make_exact_hb(macro_prob=5, grate=256))
    write_and_check("k4_macro_hb_128", make_exact_hb(macro_prob=6, grate=128))

    # k5_mtre_full0: Pure full-span mid-anneal Trellis (offset=0 instead of max(0,net.n-960))
    k5 = BASE.replace("net.solve(b,deadline,max(0,net.n-960));", "net.solve(b,deadline,0);", 1)
    assert k5 != BASE
    write_and_check("k5_mtre_full0", k5)

    # k6_mtre_full0_cut92: Full-span mid-anneal Trellis + cutoff=0.92 (reclaimed idle Band tail)
    k6 = k5.replace("double cutoff=.82;", "double cutoff=.92;", 1)
    assert k6 != k5
    write_and_check("k6_mtre_full0_cut92", k6)

    # k7_mtre_strided_cut92: Mid-anneal Trellis covers FULL span [0..net.n) with recent 640 dense + earlier strided (~1100 total, ~2x faster than full0!) + cutoff=0.92
    k7 = BASE.replace("double cutoff=.82;", "double cutoff=.92;", 1)
    old_sig = "void solve(State&s,double stop,int offset=0){"
    new_sig = "void solve(State&s,double stop,int offset=0,int strideEarly=1,int denseTail=0){"
    assert old_sig in k7
    k7 = k7.replace(old_sig, new_sig, 1)
    old_prep_r = """  copy_n(s.p.data(),N,p[n]);int r=n+1-offset;
  fill_n(bits,r,0);fill_n(trace,r,0);"""
    new_prep_r = """  copy_n(s.p.data(),N,p[n]);
  static int sel[M];int r=0;
  int cut=denseTail>0?max(offset,n-denseTail):offset;
  for(int j=offset;j<cut;j+=strideEarly)sel[r++]=j;
  for(int j=cut;j<n;j++)sel[r++]=j;
  sel[r++]=n;
  fill_n(bits,r,0);fill_n(trace,r,0);"""
    assert old_prep_r in k7
    k7 = k7.replace(old_prep_r, new_prep_r, 1)
    k7 = k7.replace("int v=p[j+offset][k];", "int v=p[sel[j]][k];", 1)
    k7 = k7.replace("net.solve(b,deadline,max(0,net.n-960));", "net.solve(b,deadline,0,3,640);", 1)
    write_and_check("k7_mtre_strided_cut92", k7)

