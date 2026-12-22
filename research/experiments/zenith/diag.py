import os, sys, subprocess, statistics as st
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

src = Path('research/sources/former_names/solver_summit.cpp').read_text()

# Inject lightweight phase-boundary instrumentation
def rep(a, b):
    global src
    assert src.count(a) == 1, f"Not unique: {a[:60]}"
    src = src.replace(a, b)

rep('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){', '''static int DIAG_maxC=0, DIAG_dpStatus=0, DIAG_dpMaxSt=0;
static long DIAG_iters=0, DIAG_acc=0, DIAG_archTry=0, DIAG_archOk=0, DIAG_pivTry=0, DIAG_pivOk=0, DIAG_chTry=0, DIAG_chOk=0;
static double DIAG_fAt[6]={-1e9,-1e9,-1e9,-1e9,-1e9,-1e9};
static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){''')

rep('  maxC=max(maxC,(int)C[k].size());\n  if(maxC>20)return;\n }',
    '  maxC=max(maxC,(int)C[k].size());\n }\n DIAG_maxC=maxC;\n if(maxC>20){DIAG_dpStatus=1;return;}')

rep('if((int)nxtL.size()>=MAX_ST)return{};',
    'DIAG_dpMaxSt=max(DIAG_dpMaxSt,(int)nxtL.size()); if((int)nxtL.size()>=MAX_ST){DIAG_dpStatus=2;return{};}')

rep('auto&fin=lay[N];if(fin.empty())return{};',
    'DIAG_dpMaxSt=max(DIAG_dpMaxSt,(int)lay[N].size()); DIAG_dpStatus=3; auto&fin=lay[N];if(fin.empty())return{};')

rep('   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))\n    for(int j=0;j<max(1,256/archEvery);j++)accepted+=arch(s,win,rng,invT,price,pressure);',
    '''   if(frac>=0.15&&DIAG_fAt[0]<-1e8)DIAG_fAt[0]=BEST_F;
   if(frac>=0.35&&DIAG_fAt[1]<-1e8)DIAG_fAt[1]=BEST_F;
   if(frac>=0.50&&DIAG_fAt[2]<-1e8)DIAG_fAt[2]=BEST_F;
   if(frac>=0.75&&DIAG_fAt[3]<-1e8)DIAG_fAt[3]=BEST_F;
   if(frac>=0.95&&DIAG_fAt[4]<-1e8)DIAG_fAt[4]=BEST_F;
   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))
    for(int j=0;j<max(1,256/archEvery);j++){DIAG_archTry++;if(arch(s,win,rng,invT,price,pressure)){accepted++;DIAG_archOk++;}}''')

rep('   if(soft&&dual.mode&&frac>=dual.start&&frac<.982&&!(iters&(dual.every-1))\n       &&dual.drive(s,win,pivotRng,invT,price,pressure))++accepted;',
    '   if(soft&&dual.mode&&frac>=dual.start&&frac<.982&&!(iters&(dual.every-1))){DIAG_pivTry++;if(dual.drive(s,win,pivotRng,invT,price,pressure)){++accepted;DIAG_pivOk++;}}')

rep('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){\n      ++accepted;if(!win.total)offerBest(s);\n     }',
    '     DIAG_chTry++;if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){\n      ++accepted;DIAG_chOk++;if(!win.total)offerBest(s);\n     }')

rep(' closeWindows();\n offerBest(s);\n BADN=0;\n}',
    ' closeWindows();\n offerBest(s);\n DIAG_fAt[5]=BEST_F; DIAG_iters=iters; DIAG_acc=accepted;\n BADN=0;\n}')

rep('  offerBest(cur);\n\n  {\n   int mobility=0;',
    '''  double DIAG_t0=elapsed(), DIAG_f0=BEST_F;
  offerBest(cur);
  {
   int mobility=0;''')

rep('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);\n   cur=BEST.p.empty()?cur:BEST;',
    '   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);\n   double DIAG_t1=elapsed(), DIAG_f1=BEST_F;\n   cur=BEST.p.empty()?cur:BEST;')

rep('    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));',
    '    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));\n    double DIAG_fTrel=BEST_F;')

rep('    w.apply(cur,rng,TL*.98);',
    '    w.apply(cur,rng,TL*.98);\n    double DIAG_fBand=BEST_F;')

rep(' fputs(buf.c_str(),stdout);',
    ''' fprintf(stderr,"DIAG N=%d maxC=%d dpSt=%d dpM=%d tSeed=%.3f F0=%.6f Fan=%.6f Ftr=%.6f Fbd=%.6f Ffin=%.6f it=%ld acc=%ld arch=%ld/%ld piv=%ld/%ld ch=%ld/%ld F15=%.6f F35=%.6f F50=%.6f F75=%.6f F95=%.6f\\n",
  N,DIAG_maxC,DIAG_dpStatus,DIAG_dpMaxSt,elapsed(),BEST_F,DIAG_fAt[5],DIAG_fAt[5],DIAG_fAt[5],BEST_F,DIAG_iters,DIAG_acc,DIAG_archOk,DIAG_archTry,DIAG_pivOk,DIAG_pivTry,DIAG_chOk,DIAG_chTry,DIAG_fAt[0],DIAG_fAt[1],DIAG_fAt[2],DIAG_fAt[3],DIAG_fAt[4]);
 fputs(buf.c_str(),stdout);''')

# Simpler: put phase F's in globals so we don't have scope issues
Path('bin/zenith/summit_diag.cpp').write_text(src)
# Fix DIAG_f0, DIAG_f1, DIAG_fTrel, DIAG_fBand scope cleanly
src2 = Path('bin/zenith/summit_diag.cpp').read_text()
src2 = src2.replace('static double DIAG_fAt[6]={-1e9,-1e9,-1e9,-1e9,-1e9,-1e9};',
                    'static double DIAG_fAt[6]={-1e9,-1e9,-1e9,-1e9,-1e9,-1e9}, DIAG_fSeed=-1e9, DIAG_fDP=-1e9, DIAG_fTr=-1e9, DIAG_fBd=-1e9, DIAG_tDP=0, DIAG_tAn=0;')
src2 = src2.replace('  else exactWindowDP(cur,min(TL*0.25,elapsed()+0.45));',
                    '  else { DIAG_fSeed=BEST_F; exactWindowDP(cur,min(TL*0.25,elapsed()+0.45)); DIAG_fDP=BEST_F; DIAG_tDP=elapsed(); }')
src2 = src2.replace('   double DIAG_t1=elapsed(), DIAG_f1=BEST_F;',
                    '   DIAG_tAn=elapsed();')
src2 = src2.replace('    double DIAG_fTrel=BEST_F;', '    DIAG_fTr=BEST_F;')
src2 = src2.replace('    double DIAG_fBand=BEST_F;', '    DIAG_fBd=BEST_F;')
src2 = src2.replace('double DIAG_t0=elapsed(), DIAG_f0=BEST_F;', 'if(DIAG_fSeed<-1e8)DIAG_fSeed=BEST_F; if(DIAG_fDP<-1e8)DIAG_fDP=BEST_F;')
src2 = src2.replace('elapsed(),BEST_F,DIAG_fAt[5],DIAG_fAt[5],DIAG_fAt[5],BEST_F',
                    'DIAG_tDP,DIAG_fSeed,DIAG_fDP,DIAG_fAt[5],DIAG_fTr,DIAG_fBd,BEST_F')
src2 = src2.replace('tSeed=%.3f F0=%.6f Fan=%.6f Ftr=%.6f Fbd=%.6f Ffin=%.6f',
                    'tDP=%.3f Fsd=%.6f Fdp=%.6f Fan=%.6f Ftr=%.6f Fbd=%.6f Ffn=%.6f')
Path('bin/zenith/summit_diag.cpp').write_text(src2)

subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', 'bin/zenith/summit_diag.cpp', '-o', 'bin/zenith/summit_diag'], check=True)
print("Compiled bin/zenith/summit_diag OK")

cases = sorted(Path('bin/cf_local/cases/s1217a').glob('p*_s00_*.in'))
out_dir = Path('bin/zenith/diag1')
out_dir.mkdir(parents=True, exist_ok=True)

def run_one(args):
    f, tag, seed, tl = args
    outp = out_dir / f'{f.stem}_{tag}.out'
    logp = out_dir / f'{f.stem}_{tag}.log'
    env = dict(os.environ, ROUTE_RNG=str(seed), ROUTE_TL=str(tl))
    with f.open() as inp, outp.open('w') as out, logp.open('w') as log:
        subprocess.run(['bin/zenith/summit_diag'], stdin=inp, stdout=out, stderr=log, check=True, env=env)
    sc = subprocess.check_output(['bin/stride/score', str(f), str(outp)], text=True).splitlines()
    assert sc[0] == 'valid: yes', f"Invalid {f} {tag}: {sc}"
    cost, bud = int(sc[1].split()[1]), int(sc[1].split()[-1])
    gain = float(sc[2].split()[1])
    risk = float(sc[3].split()[1])
    pts = float(sc[-1].split()[-1])
    perm = list(map(int, outp.read_text().split()))
    diag = {}
    for tok in logp.read_text().strip().split()[1:]:
        k, v = tok.split('=')
        diag[k] = v
    return f.stem[:3], tag, pts, cost/bud, gain, risk, perm, diag

jobs = []
for f in cases:
    jobs.append((f, 's1', 12345, 1.8))
    jobs.append((f, 's2', 54321, 1.8))
    jobs.append((f, 'x3', 12345, 5.4))

res = {}
with ThreadPoolExecutor(max_workers=8) as ex:
    for r in ex.map(run_one, jobs):
        res[(r[0], r[1])] = r

def overlap(p1, p2):
    e1 = set(zip(p1, p1[1:]))
    e2 = set(zip(p2, p2[1:]))
    return len(e1 & e2) / max(1, len(e1))

print(f"{'Prof':4s} {'N':>3s} {'mC':>3s} {'dp':>2s} | {'pts_s1':>7s} {'s2-s1':>7s} {'x3-s1':>7s} {'ovlp':>5s} | {'C/B':>5s} {'G%':>5s} {'E':>5s} | {'dTrel':>6s} {'dBand':>6s} {'dPol':>6s} | {'it(k)':>6s} {'arch%':>5s} {'ch%':>5s}")
tot_s1 = tot_s2 = tot_x3 = 0
for f in cases:
    p = f.stem[:3]
    _, _, p1, cb, g1, r1, perm1, d1 = res[(p, 's1')]
    _, _, p2, _, _, _, perm2, _ = res[(p, 's2')]
    _, _, px, _, _, _, permx, _ = res[(p, 'x3')]
    tot_s1 += p1; tot_s2 += p2; tot_x3 += px
    N = int(d1['N'])
    ov = overlap(perm1, perm2)
    fan = float(d1['Fan']); ftr = float(d1['Ftr']); fbd = float(d1['Fbd']); ffn = float(d1['Ffn'])
    dtr = (ftr - fan)*1e4 if ftr > -1e8 else 0
    dbd = (fbd - ftr)*1e4 if fbd > -1e8 and ftr > -1e8 else 0
    dpo = (ffn - fbd)*1e4 if fbd > -1e8 else (ffn - fan)*1e4
    a_ok, a_tr = map(int, d1['arch'].split('/'))
    c_ok, c_tr = map(int, d1['ch'].split('/'))
    print(f"{p:4s} {N:3d} {d1['maxC']:>3s} {d1['dpSt']:>2s} | {p1:7.4f} {p2-p1:+7.4f} {px-p1:+7.4f} {ov:5.2f} | {cb:5.3f} {g1/(N-1):5.1f} {r1:5.1f} | {dtr:+6.2f} {dbd:+6.2f} {dpo:+6.2f} | {int(d1['it'])/1000:6.0f} {100*a_ok/max(1,a_tr):5.1f} {100*c_ok/max(1,c_tr):5.1f}")
print(f"TOT            | {tot_s1:7.4f} {tot_s2-tot_s1:+7.4f} {tot_x3-tot_s1:+7.4f}")
