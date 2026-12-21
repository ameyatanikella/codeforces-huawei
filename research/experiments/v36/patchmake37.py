def patch37(counters):
 add('static void anneal(State&s,RNG&rng,double deadline',inc('../v37/patch_arcs'))
 add(' static Pivot dual;RNG pivotRng(rng.s^0xabb195c18ULL);',' RNG patchRng(rng.s^0xaaafc034725ULL);')
 add('   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);','''   if(soft&&patchArcs.freq&&frac>=patchArcs.start&&frac<patchArcs.stop&&!(iters&(patchArcs.freq-1)))
    accepted+=patchArcs.drive(s,win,patchRng,price,pressure,1./invT);''')
 if counters:
  add(' int a[505],b[505],at[505],after[505],n,m,gi,ei;',' long long attempts=0,both=0,valid=0,trials=0,chosen=0,far=0,rotated=0,changes=0,large=0;')
  add('  int h=kind==2?pairs*2:2+2*r.range(pairs),c[20];','  ++attempts;')
  add('  if(!optimize(s,w,price,pressure,scale*temp*coins[r.next()&4095]))return false;', '  ++both;')
  add('    int u=i?a[i-1]:N,z=a[i];','    ++trials;')
  add('  best=0.;gap=-1;', '  ++valid;')
  add('  s.init(p);w.init(s);','''  ++chosen;
  int k=0,mx=0;
  for(int i=0;i<N;i++){k+=s.at(s.pos[p[i]]+1)!=(i+1<N?p[i+1]:-1);mx=max(mx,abs(i-s.pos[p[i]]));}
  changes+=k;large+=k>=5;far+=mx>24;rotated+=m>1&&rot!=0;''')
  add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist){auto &a=patchArcs;fprintf(stderr,"PATCH %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",a.attempts,a.both,a.valid,a.trials,a.chosen,a.far,a.rotated,a.changes,a.large);}''')
