import subprocess, time

src = open('research/sources/former_names/solver_v38_original.cpp').read()

# Add fine-grained timing probes inside anneal using steady_clock (sampled or per-call for infrequent ops)
s = src
prof_decl = r'''
struct Prof {
 double t_fan=0, t_quick=0, t_braid=0, t_heat=0, t_prop=0;
 double t_chain=0, t_lift=0, t_piv=0, t_rerank=0, t_mtre=0, t_eval=0, t_apply=0;
 long n_fan=0, n_quick=0, n_braid=0, n_heat=0, n_prop=0, n_chain=0, n_lift=0, n_piv=0;
 long a_fan=0, a_quick=0, a_braid=0, a_heat=0, a_prop=0, a_chain=0, a_lift=0, a_piv=0;
 double curve[17]={};
} PF;
static inline double nows(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}
'''
s = s.replace('static State BEST;', prof_decl + '\nstatic State BEST;', 1)

# Instrument operator selection & timings in anneal
old_block = '''  if(shortlist&&iters%GRate==0){
   if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;
  }else if(shortlist && (rng.s>>60)<(unsigned)mode){
   if(!((rng.s&7)?braid(s,rng,m,width,bias):four(s,rng,m,width,bias)))continue;
  }else if(shortlist && int((rng.s>>60))<mode+fq){
   if((int)(rng.s>>48&15)<chance){
    if(!fan(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;
   }else if(!quick(s,rng,m))continue;
  }else if(!propose(s,rng,m,shortlist))continue;'''

new_block = '''  int opKind=0;
  double t0=nows();
  if(shortlist&&iters%GRate==0){
   opKind=1; PF.n_heat++;
   bool ok=heatBath(s,rng,m,invT,price,soft?pressure:0,carry);
   PF.t_heat+=nows()-t0; if(!ok)continue;
  }else if(shortlist && (rng.s>>60)<(unsigned)mode){
   opKind=2; PF.n_braid++;
   bool ok=((rng.s&7)?braid(s,rng,m,width,bias):four(s,rng,m,width,bias));
   PF.t_braid+=nows()-t0; if(!ok)continue;
  }else if(shortlist && int((rng.s>>60))<mode+fq){
   if((int)(rng.s>>48&15)<chance){
    opKind=3; PF.n_fan++;
    bool ok=fan(s,rng,m,invT,price,pressure*min(10,win.total),carry);
    PF.t_fan+=nows()-t0; if(!ok)continue;
   }else{
    opKind=4; PF.n_quick++;
    bool ok=quick(s,rng,m);
    PF.t_quick+=nows()-t0; if(!ok)continue;
   }
  }else{
   opKind=5; PF.n_prop++;
   bool ok=propose(s,rng,m,shortlist);
   PF.t_prop+=nows()-t0; if(!ok)continue;
  }
  double t1=nows();'''

assert old_block in s, "old_block not found"
s = s.replace(old_block, new_block, 1)

# Time Pivot, mTre, rerank, chainStep, lift
s = s.replace(
 '   if(soft&&dual.mode&&frac>=dual.start&&frac<.982&&!(iters&(dual.every-1))\n       &&dual.drive(s,win,pivotRng,invT,price,pressure))++accepted;',
 '   if(soft&&dual.mode&&frac>=dual.start&&frac<.982&&!(iters&(dual.every-1))){double tp=nows();PF.n_piv++;if(dual.drive(s,win,pivotRng,invT,price,pressure)){++accepted;PF.a_piv++;}PF.t_piv+=nows()-tp;}', 1
)
s = s.replace(
 '    net.solve(b,deadline,max(0,net.n-960));',
 '    {double tm0=nows();net.solve(b,deadline,max(0,net.n-960));PF.t_mtre+=nows()-tm0;}', 1
)
s = s.replace(
 '     rerank(s,u);\n     rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,shortlist);fillQ((u+1)%N,shortlist);',
 '     {double tr0=nows();rerank(s,u);rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,shortlist);fillQ((u+1)%N,shortlist);PF.t_rerank+=nows()-tr0;}', 1
)
s = s.replace(
 '     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){',
 '     double tc0=nows();PF.n_chain++;bool cok=chainStep(s,win,m,d+coin,price,pressure,prevDepth);PF.t_chain+=nows()-tc0;if(cok){PF.a_chain++;', 1
)
s = s.replace(
 '    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){',
 '    if(!m.type&&int(rng.s>>50&15)<liftR){double tl0=nows();PF.n_lift++;bool lok=lift(s,m,win,coin,price,pressure,rng);PF.t_lift+=nows()-tl0;if(lok){PF.a_lift++;', 1
)
s = s.replace(
 '     accepted++;if(!win.total)offerBest(s);\n    }\n    continue;',
 '     accepted++;if(!win.total)offerBest(s);\n    }}\n    continue;', 1
)
s = s.replace(
 '  accepted++;',
 '  accepted++; if(opKind==1)PF.a_heat++;else if(opKind==2)PF.a_braid++;else if(opKind==3)PF.a_fan++;else if(opKind==4)PF.a_quick++;else PF.a_prop++; PF.t_eval+=nows()-t1;', 1
)
s = s.replace(
 '   double frac=(t-start)*invDur;fraction=frac;',
 '   double frac=(t-start)*invDur;fraction=frac;\n   if(mainPass){int ci=min(16,max(0,int(frac*16)));if(PF.curve[ci]==0&&!BEST.p.empty())PF.curve[ci]=BEST_F;}', 1
)
s = s.replace(
 ' fputs(buf.c_str(),stdout);',
 ''' fprintf(stderr, "PROF fan=%.3f(%ld/%ld) quick=%.3f(%ld/%ld) braid=%.3f(%ld/%ld) heat=%.3f(%ld/%ld) prop=%.3f(%ld/%ld) | chain=%.3f(%ld/%ld) lift=%.3f(%ld/%ld) piv=%.3f(%ld/%ld) rerank=%.3f mTre=%.3f\\n",
  PF.t_fan,PF.a_fan,PF.n_fan, PF.t_quick,PF.a_quick,PF.n_quick, PF.t_braid,PF.a_braid,PF.n_braid,
  PF.t_heat,PF.a_heat,PF.n_heat, PF.t_prop,PF.a_prop,PF.n_prop,
  PF.t_chain,PF.a_chain,PF.n_chain, PF.t_lift,PF.a_lift,PF.n_lift, PF.t_piv,PF.a_piv,PF.n_piv,
  PF.t_rerank, PF.t_mtre);
 fprintf(stderr, "CURVE");
 for(int i=0;i<=16;i++)fprintf(stderr," %.5f",PF.curve[i]);
 fprintf(stderr," final=%.5f\\n",BEST_F);
 fputs(buf.c_str(),stdout);''', 1
)

open('research/experiments/v39_fresh/prof_v38.cpp', 'w').write(s)
subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', 'research/experiments/v39_fresh/prof_v38.cpp', '-o', 'research/experiments/v39_fresh/prof_v38'], check=True)

for fn in ['p03_s00_N497', 'p06_s00_N497', 'p10_s00_N497', 'p15_s00_N493', 'p23_s00_N497']:
    p = f'bin/cf_local/cases/v39_dev1/{fn}.in'
    r = subprocess.run(['research/experiments/v39_fresh/prof_v38'], stdin=open(p,'rb'), capture_output=True, text=True, env={'ROUTE_TL':'2.0'})
    print(f'=== {fn} ===')
    print(r.stderr.strip())
