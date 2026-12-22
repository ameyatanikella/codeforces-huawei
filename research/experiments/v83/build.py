from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('static double coins[4096];','''static double coins[4096],reservoir,part;
static inline double allowance(double draw){return draw+part*(reservoir-draw);}''')
s=s.replace('double coin=coins[b&4095]*th;', 'double coin=allowance(coins[b&4095])*th;')
s=s.replace('double coin=carry>=0?carry:coins[rng.next()&4095]/invT;', 'double coin=carry>=0?carry:allowance(coins[rng.next()&4095])/invT;')
s=s.replace(' double nextMerge=.625;', ''' double portion=atof(envs("PART",".6")),originR=atof(envs("ON",".24"));
 const int interval=atoi(envs("SPAN","128"));
 double energy=0;
 long observed=-1;
 RNG thermal(rng.s^0x522870);
 double nextMerge=.625;''')
s=s.replace('  extension=recovery/invT;', '''  if(!(iters&255))part=(soft&&fraction>originR&&fraction<.94)?portion:0.;
  if(part>0&&(observed!=accepted||!(iters&(interval-1)))){
   double v=s.F()-(price-1)*s.cost*INV_B-pressure*win.total;
   if(!(iters&(interval-1))||!(iters&255))reservoir=coins[thermal.next()&4095];
   else reservoir=clamp(reservoir+(v-energy)*invT,0.,4.);
   energy=v;observed=accepted;
  }
  extension=recovery/invT;''')
s=s.replace(' BADN=0;\n}', ''' if(getenv("TRACE83"))fprintf(stderr,"%ld %ld\\n",iters,accepted);
 BADN=0;
}''')
Path('research/sources/former_names/solver_v83.cpp').write_text(s)
