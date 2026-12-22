#!/usr/bin/env python3
"""Exact Multilevel V-Cycle falsification test using v38_original itself on contracted L=2 / L=3 instances!"""
import math, os, subprocess, sys

def parse_inst(path):
    toks = open(path).read().split()
    it = iter(toks)
    N = int(next(it)); L0 = int(next(it)); B = int(next(it))
    Q=[]; O=[]; P=[]; PO=[]
    for _ in range(N):
        Q.append(float(next(it))); O.append(int(next(it))); P.append(int(next(it))); PO.append(int(next(it)))
    S = [[float(next(it)) for _ in range(N)] for _ in range(N)]
    R = [[float(next(it)) for _ in range(N)] for _ in range(N)]
    M = int(next(it))
    arcs = [(int(next(it))-1, int(next(it))-1) for _ in range(M)]
    lo=[]; hi=[]
    for _ in range(N): lo.append(int(next(it))-1); hi.append(int(next(it))-1)
    return dict(N=N, L0=L0, B=B, Q=Q, O=O, P=P, PO=PO, S=S, R=R, arcs=arcs, lo=lo, hi=hi)

def contract_order(inst, order, L=2, phase=0):
    """Contract valid order into exact length-L super-agents (with prefix/suffix pinned if rem>0)."""
    N = inst['N']; L0 = inst['L0']; B = inst['B']
    Q = inst['Q']; O = inst['O']; P = inst['P']; PO = inst['PO']
    S = inst['S']; R = inst['R']; lo = inst['lo']; hi = inst['hi']

    # Build chains: optional pinned prefix of length `phase`, then length-L blocks, then optional pinned suffix
    chains = []
    pinned = []
    idx = 0
    if phase > 0:
        chains.append(order[:phase]); pinned.append(0); idx = phase
    while idx + L <= N:
        chains.append(order[idx:idx+L]); pinned.append(-1); idx += L
    if idx < N:
        chains.append(order[idx:]); pinned.append(len(chains))

    K = len(chains)
    cid = [-1] * N
    for a, ch in enumerate(chains):
        for v in ch: cid[v] = a

    # Compute exact internal cost, gain, risk
    G_int = 0.0; C_int = 0
    O_c = []; P_c = []; Q_c = []; PO_c = [0]*K
    lo_c = []; hi_c = []
    # Note: if phase > 0, chain 0 is pinned at slot 0 (orig pos 0), and chain a (1<=a<=...) starts at phase + (a-1)*L!
    for a, ch in enumerate(chains):
        O_c.append(sum(O[v] for v in ch))
        P_c.append(sum(P[v] for v in ch))
        Q_c.append(sum(Q[v] for v in ch))
        ctx = 0
        for r, v in enumerate(ch):
            C_int += ctx * P[v] + O[v] * PO[v]
            ctx += O[v]
            if r + 1 < len(ch): G_int += S[v][ch[r+1]]
        if pinned[a] >= 0:
            lo_c.append(a); hi_c.append(a)
        else:
            loOrig = max(lo[v] - r for r, v in enumerate(ch))
            hiOrig = min(hi[v] - r for r, v in enumerate(ch))
            # origStart(slot) = phase + (slot - (1 if phase>0 else 0)) * L
            off = 1 if phase > 0 else 0
            # phase + (slot - off)*L >= loOrig  =>  slot >= off + ceil((loOrig - phase)/L)
            # phase + (slot - off)*L <= hiOrig  =>  slot <= off + floor((hiOrig - phase)/L)
            lc = off + math.ceil((loOrig - phase) / L)
            hc = off + math.floor((hiOrig - phase) / L)
            lc = max(off, min(a, lc))
            hc = min(K - 1 - (1 if pinned[-1] >= 0 else 0), max(a, hc))
            lo_c.append(lc); hi_c.append(hc)

    Q_c[0] += G_int
    # Put C_int into PO_c cleanly (keeping exact B so C/B slope is 100% identical!)
    # Distribute C_int across chains with O_c[a] > 0 so sum(O_c[a]*PO_c[a]) ~= C_int
    remC = C_int
    for a in sorted(range(K), key=lambda i: -O_c[i]):
        if O_c[a] > 0 and remC > 0:
            q = remC // O_c[a]
            PO_c[a] = q
            remC -= q * O_c[a]

    # Contracted precedence arcs
    c_arcs = set()
    for u, v in inst['arcs']:
        a, b = cid[u], cid[v]
        if a != b:
            assert a < b, "Order was not topological!"
            c_arcs.add((a, b))

    # Write standard .in file
    lines = [f"{K} {L0} {B}"]
    for a in range(K):
        lines.append(f"{Q_c[a]:.6f} {O_c[a]} {P_c[a]} {PO_c[a]}")
    for a in range(K):
        ta = chains[a][-1]
        lines.append(" ".join(f"{S[ta][chains[b][0]]:.3f}" for b in range(K)))
    for a in range(K):
        ta = chains[a][-1]
        lines.append(" ".join(f"{R[ta][chains[b][0]]:.3f}" for b in range(K)))
    lines.append(str(len(c_arcs)))
    for a, b in sorted(c_arcs):
        lines.append(f"{a+1} {b+1}")
    for a in range(K):
        lines.append(f"{lo_c[a]+1} {hi_c[a]+1}")
    return "\n".join(lines) + "\n", chains

def score(inst_path, order):
    open("/tmp/vc_sc.out", "w").write(" ".join(str(x+1) for x in order) + "\n")
    out = subprocess.check_output(["bin/scorer", inst_path, "/tmp/vc_sc.out"], text=True)
    ok = "valid: yes" in out
    pts = float([l for l in out.splitlines() if l.startswith("points:")][0].split()[1]) if ok else 0.0
    return ok, pts

# Build v38 binary with optional START_FILE + V_T0S env var
src = open("research/sources/former_names/solver_v38_original.cpp").read()
hook = """
 const char* sf=getenv("START_FILE");
 if(sf){
  FILE* fp=fopen(sf,"r");
  if(fp){
   vector<int> sp(N);
   for(int i=0;i<N;i++)if(fscanf(fp,"%d",&sp[i])==1)sp[i]--;
   fclose(fp);
   if(validOrder(sp)&&fullCost(sp)<=B){cur.init(sp); BEST=cur; BEST_F=cur.F();}
  }
 }
"""
src = src.replace("offerBest(cur);\n bool exact=N<=10&&smallSearch(cur,TL*0.8);", hook + "\n offerBest(cur);\n bool exact=N<=10&&smallSearch(cur,TL*0.8);", 1)
src = src.replace("double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);",
                  'double T0=adapt?scale*(mainPass?0.38*atof(envs("V_T0S","1.0")):0.135):heat*estimateT0(s,rng,1);', 1)
src = src.replace("const double factor=2.09,initprice=0.71,pEnd=0.747;",
                  'const double factor=2.09; const double initprice=atof(envs("V_IP","0.71")),pEnd=0.747;', 1)
open("research/experiments/v39_fresh/v38_warm.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "research/experiments/v39_fresh/v38_warm.cpp", "-o", "research/experiments/v39_fresh/v38_warm"])
V38 = "research/experiments/v39_fresh/v38_warm"

# Test V-Cycle on p03_s00, p10_s00, p23_s00!
# Compare:
#   (A) Flat v38 at TL=2.0s
#   (B) V-Cycle: 0.35s fine -> contract L=2 (0.55s coarse v38!) -> expand -> 1.10s fine v38 (warm T0S=0.5, IP=0.2)
#   (C) V-Cycle L=3: 0.35s fine -> contract L=3 (0.45s coarse v38!) -> expand -> 1.20s fine v38 (warm T0S=0.5, IP=0.2)
#   (D) Also check: What does 0.55s coarse v38 ALONE gain on top of a CONVERGED 2.0s v38 route?! (ZERO-NOISE TEST!)
for tc in ["p03_s00_N497.in", "p10_s00_N497.in", "p23_s00_N497.in"]:
    p = "bin/cf_local/cases/s1217a/" + tc
    inst = parse_inst(p)
    env = os.environ.copy(); env["ROUTE_RNG"] = "1"

    # Flat 2.0s
    env["ROUTE_TL"] = "2.0"
    out_flat = subprocess.check_output([V38], stdin=open(p), env=env, text=True)
    ord_flat = [int(x)-1 for x in out_flat.split()]
    _, pts_flat = score(p, ord_flat)

    # Zero-noise test (D): contract CONVERGED 2.0s ord_flat with L=2 and L=3 and run coarse v38 for 0.5s!
    best_d2 = pts_flat; best_d3 = pts_flat
    for L, ph in [(2, 0), (2, 1), (3, 0), (3, 1)]:
        ctxt, chains = contract_order(inst, ord_flat, L=L, phase=ph)
        open("/tmp/coarse.in", "w").write(ctxt)
        # Also write identity start (0..K-1) so coarse v38 starts FROM ord_flat!
        open("/tmp/cstart.out", "w").write(" ".join(str(i+1) for i in range(len(chains))) + "\n")
        e2 = os.environ.copy(); e2["ROUTE_TL"] = "0.5"; e2["ROUTE_RNG"] = "1"; e2["START_FILE"] = "/tmp/cstart.out"
        cout = subprocess.check_output([V38], stdin=open("/tmp/coarse.in"), env=e2, text=True)
        cord = [int(x)-1 for x in cout.split()]
        exp_ord = [v for a in cord for v in chains[a]]
        ok, pts = score(p, exp_ord)
        if L == 2: best_d2 = max(best_d2, pts)
        else: best_d3 = max(best_d3, pts)

    # Equal-time V-Cycle (B): 0.35s fine -> 0.50s coarse L=2 -> 1.15s fine warm
    e1 = os.environ.copy(); e1["ROUTE_TL"] = "0.35"; e1["ROUTE_RNG"] = "1"
    o0 = [int(x)-1 for x in subprocess.check_output([V38], stdin=open(p), env=e1, text=True).split()]
    _, pts0 = score(p, o0)
    ctxt, chains = contract_order(inst, o0, L=2, phase=0)
    open("/tmp/coarse.in", "w").write(ctxt)
    open("/tmp/cstart.out", "w").write(" ".join(str(i+1) for i in range(len(chains))) + "\n")
    e2 = os.environ.copy(); e2["ROUTE_TL"] = "0.50"; e2["ROUTE_RNG"] = "1"; e2["START_FILE"] = "/tmp/cstart.out"
    cord = [int(x)-1 for x in subprocess.check_output([V38], stdin=open("/tmp/coarse.in"), env=e2, text=True).split()]
    o1 = [v for a in cord for v in chains[a]]
    ok1, pts1 = score(p, o1)
    open("/tmp/vc_mid.out", "w").write(" ".join(str(x+1) for x in o1) + "\n")
    e3 = os.environ.copy(); e3["ROUTE_TL"] = "1.15"; e3["ROUTE_RNG"] = "1"; e3["START_FILE"] = "/tmp/vc_mid.out"; e3["V_T0S"] = "0.55"; e3["V_IP"] = "0.25"
    o2 = [int(x)-1 for x in subprocess.check_output([V38], stdin=open(p), env=e3, text=True).split()]
    _, pts2 = score(p, o2)

    ov = len(set(zip(o2, o2[1:])) & set(zip(ord_flat, ord_flat[1:]))) / (len(o2)-1) * 100
    print(f"{tc:16s} flat2s={pts_flat:.4f} | postCoarse(L2={best_d2-pts_flat:+.4f}, L3={best_d3-pts_flat:+.4f}) | VCycle(0.35s={pts0:.4f} -> coarseL2={pts1:.4f}[ok={ok1}] -> fin2s={pts2:.4f}, d={pts2-pts_flat:+.4f}, ov={ov:.1f}%)")
