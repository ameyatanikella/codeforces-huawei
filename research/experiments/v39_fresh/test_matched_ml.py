#!/usr/bin/env python3
"""Falsification test of Hypothesis 2: Matching-Coarsened L=2 Exact Instance solved by v38's own engine!"""
import math, os, subprocess, sys

V38 = "research/experiments/v39_fresh/v38_warm"

# Patch v38_warm so START_FILE repairs 1-slot window discrepancies cleanly via repairToward(sp)!
src = open("research/sources/former_names/solver_v38_original.cpp").read()
hook = """
 const char* sf=getenv("START_FILE");
 if(sf){
  FILE* fp=fopen(sf,"r");
  if(fp){
   vector<int> sp(N);
   for(int i=0;i<N;i++)if(fscanf(fp,"%d",&sp[i])==1)sp[i]--;
   fclose(fp);
   if(!validOrder(sp))sp=repairToward(sp);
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
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "research/experiments/v39_fresh/v38_warm.cpp", "-o", V38])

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

def score(inst_path, order):
    open("/tmp/vc_sc.out", "w").write(" ".join(str(x+1) for x in order) + "\n")
    r = subprocess.run(["bin/scorer", inst_path, "/tmp/vc_sc.out"], capture_output=True, text=True)
    ok = "valid: yes" in r.stdout
    pts = 0.0
    for l in r.stdout.splitlines():
        if l.startswith("points:"): pts = float(l.split()[1])
    return ok, pts

def build_matched_L2(inst, tax_w=0.25, inv_w=1.0):
    N = inst['N']; L0 = inst['L0']; B = inst['B']
    Q = inst['Q']; O = inst['O']; P = inst['P']; PO = inst['PO']
    S = inst['S']; R = inst['R']; lo = inst['lo']; hi = inst['hi']
    arcs = inst['arcs']

    adj = [set() for _ in range(N)]
    for u, v in arcs: adj[u].add(v)
    anc = [0] * N; desc = [0] * N
    indeg = [0]*N
    for u, v in arcs: indeg[v] += 1
    q = [u for u in range(N) if indeg[u] == 0]
    topo = []
    while q:
        u = q.pop(); topo.append(u)
        for v in adj[u]:
            indeg[v] -= 1
            if indeg[v] == 0: q.append(v)
    for u in topo:
        for v in adj[u]: anc[v] |= anc[u] | (1 << u)
    for u in reversed(topo):
        for v in adj[u]: desc[u] |= desc[v] | (1 << v)

    Qsum = sum(Q)
    maxRowS = sum(max(S[i][j] for j in range(N) if j != i) for i in range(N))
    invQG = 1.0 / max(1.0, Qsum + 0.7 * maxRowS)
    invB = 1.0 / B

    res = [0.0]*N; bid = [0.0]*N
    for _ in range(2):
        for u in range(N):
            best = -1e9
            for v in range(N):
                if u != v and lo[u] < hi[v] and not ((anc[u] >> v) & 1):
                    val = S[u][v]*invQG - 0.002*R[u][v] - bid[v]
                    if val > best: best = val
            res[u] = 0.5*res[u] + 0.5*max(0.0, best)
        for v in range(N):
            best = -1e9
            for u in range(N):
                if u != v and lo[u] < hi[v] and not ((anc[u] >> v) & 1):
                    val = S[u][v]*invQG - 0.002*R[u][v] - res[u]
                    if val > best: best = val
            bid[v] = 0.5*bid[v] + 0.5*max(0.0, best)

    cands = []
    for u in range(N):
        row = []
        for v in range(N):
            if u == v or lo[u] >= hi[v]: continue
            if (anc[u] >> v) & 1: continue
            if (desc[u] & anc[v]) != 0: continue
            loOrig = max(lo[u], lo[v] - 1)
            hiOrig = min(hi[u], hi[v] - 1)
            if loOrig > hiOrig: continue
            inv_cost = max(0, O[u]*P[v] - O[v]*P[u]) * invB
            mid_u = 0.5*(lo[u]+hi[u]); mid_v = 0.5*(lo[v]+hi[v])
            sc = S[u][v]*invQG - 0.002*R[u][v] - inv_w*inv_cost - 0.5*(res[u]+bid[v]) - tax_w*abs(mid_u-mid_v)/N*0.003
            row.append((sc, u, v))
        row.sort(reverse=True)
        cands.extend(row[:12])
    cands.sort(reverse=True)

    used = [False]*N
    chains = []
    comp_anc = list(anc); comp_desc = list(desc)

    for sc, u, v in cands:
        if used[u] or used[v]: continue
        if (comp_anc[u] >> v) & 1: continue
        inter = (comp_desc[u] & comp_anc[v]) & ~(1 << u) & ~(1 << v)
        if inter != 0: continue
        used[u] = used[v] = True
        chains.append([u, v])
        new_anc = comp_anc[u] | comp_anc[v]
        new_desc = comp_desc[u] | comp_desc[v]
        uv_mask = (1 << u) | (1 << v)
        comp_anc[u] = comp_anc[v] = new_anc
        comp_desc[u] = comp_desc[v] = new_desc
        for x in range(N):
            if x == u or x == v: continue
            if (new_anc >> x) & 1: comp_desc[x] |= new_desc | uv_mask
            if (new_desc >> x) & 1: comp_anc[x] |= new_anc | uv_mask

    rem = [x for x in range(N) if not used[x]]
    rem.sort(key=lambda x: (lo[x] + hi[x], O[x]/max(1, P[x])))
    rem2 = []
    i = 0
    while i < len(rem):
        if i + 1 < len(rem):
            u, v = rem[i], rem[i+1]
            loO = max(lo[u], lo[v]-1); hiO = min(hi[u], hi[v]-1)
            if loO <= hiO and not ((comp_anc[u] >> v) & 1) and (((comp_desc[u] & comp_anc[v]) & ~(1<<u) & ~(1<<v)) == 0):
                chains.append([u, v])
                new_anc = comp_anc[u] | comp_anc[v]
                new_desc = comp_desc[u] | comp_desc[v]
                uv_mask = (1 << u) | (1 << v)
                for x in range(N):
                    if x == u or x == v: continue
                    if (new_anc >> x) & 1: comp_desc[x] |= new_desc | uv_mask
                    if (new_desc >> x) & 1: comp_anc[x] |= new_anc | uv_mask
                i += 2; continue
        rem2.append(rem[i]); i += 1
    for x in rem2:
        chains.append([x])

    K = len(chains)
    cid = [-1]*N
    for a, ch in enumerate(chains):
        for v in ch: cid[v] = a

    G_int = 0.0; C_int = 0
    O_c = []; P_c = []; Q_c = []; PO_c = [0]*K
    lo_c = []; hi_c = []
    avgL = N / K
    for a, ch in enumerate(chains):
        O_c.append(sum(O[v] for v in ch))
        P_c.append(sum(P[v] for v in ch))
        Q_c.append(sum(Q[v] for v in ch))
        ctx = 0
        for r, v in enumerate(ch):
            C_int += ctx * P[v] + O[v] * PO[v]
            ctx += O[v]
            if r + 1 < len(ch): G_int += S[v][ch[r+1]]
        loOrig = max(lo[v] - r for r, v in enumerate(ch))
        hiOrig = min(hi[v] - r for r, v in enumerate(ch))
        # Exact conservative windows so every coarse solution is guaranteed window-valid (or within 1 slot)!
        lc = max(0, min(K - 1, int(math.ceil(loOrig / avgL))))
        hc = max(lc, min(K - 1, int(math.floor(hiOrig / avgL))))
        lo_c.append(lc); hi_c.append(hc)

    Q_c[0] += G_int
    remC = C_int
    for a in sorted(range(K), key=lambda i: -O_c[i]):
        if O_c[a] > 0 and remC > 0:
            q = remC // O_c[a]
            PO_c[a] = q
            remC -= q * O_c[a]

    c_arcs = set()
    for u, v in arcs:
        a, b = cid[u], cid[v]
        if a != b: c_arcs.add((a, b))

    lines = [f"{K} {L0} {B}"]
    for a in range(K): lines.append(f"{Q_c[a]:.6f} {O_c[a]} {P_c[a]} {PO_c[a]}")
    for a in range(K):
        ta = chains[a][-1]
        lines.append(" ".join(f"{S[ta][chains[b][0]]:.3f}" for b in range(K)))
    for a in range(K):
        ta = chains[a][-1]
        lines.append(" ".join(f"{R[ta][chains[b][0]]:.3f}" for b in range(K)))
    lines.append(str(len(c_arcs)))
    for a, b in sorted(c_arcs): lines.append(f"{a+1} {b+1}")
    for a in range(K): lines.append(f"{lo_c[a]+1} {hi_c[a]+1}")
    return "\n".join(lines) + "\n", chains, len(rem2)

for tc in ["p03_s00_N497.in", "p10_s00_N497.in", "p23_s00_N497.in"]:
    p = "bin/cf_local/cases/s1217a/" + tc
    inst = parse_inst(p)
    e0 = os.environ.copy(); e0["ROUTE_TL"] = "2.0"; e0["ROUTE_RNG"] = "1"
    o_flat = [int(x)-1 for x in subprocess.check_output([V38], stdin=open(p), env=e0, text=True).split()]
    _, pts_flat = score(p, o_flat)

    ctxt, chains, nsing = build_matched_L2(inst, tax_w=0.25, inv_w=1.0)
    open("/tmp/m2.in", "w").write(ctxt)
    e1 = os.environ.copy(); e1["ROUTE_TL"] = "0.45"; e1["ROUTE_RNG"] = "1"
    r1 = subprocess.run([V38], stdin=open("/tmp/m2.in"), capture_output=True, env=e1, text=True)
    if r1.returncode != 0 or not r1.stdout.strip():
        print(f"{tc}: coarse v38 failed rc={r1.returncode}")
        continue
    cord = [int(x)-1 for x in r1.stdout.split()]
    o_mid = [v for a in cord for v in chains[a]]
    ok_mid, pts_mid = score(p, o_mid)
    open("/tmp/m2_mid.out", "w").write(" ".join(str(x+1) for x in o_mid) + "\n")

    for tag, t0s, ip in [("hot", "1.0", "0.71"), ("warm", "0.55", "0.25"), ("cool", "0.35", "0.10")]:
        e2 = os.environ.copy(); e2["ROUTE_TL"] = "1.55"; e2["ROUTE_RNG"] = "1"; e2["START_FILE"] = "/tmp/m2_mid.out"; e2["V_T0S"] = t0s; e2["V_IP"] = ip
        o_fin = [int(x)-1 for x in subprocess.check_output([V38], stdin=open(p), env=e2, text=True).split()]
        ok_fin, pts_fin = score(p, o_fin)
        ov = len(set(zip(o_fin, o_fin[1:])) & set(zip(o_flat, o_flat[1:]))) / (len(o_fin)-1) * 100
        print(f"{tc:16s} K={len(chains)}(s={nsing}) mid={pts_mid:.4f}[ok={ok_mid}] | {tag:4s} fin={pts_fin:.4f} vs flat={pts_flat:.4f} (d={pts_fin-pts_flat:+.4f}, ov={ov:.1f}%)")
