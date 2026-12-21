exec(open('current.py').read())
add('struct Trellis{',inc('ordergap'))
rep(' int16_t p[M][505];',' int16_t p[M][505];\n unsigned char omit[M][505]={};')
add('  copy_n(s.p.data(),N,p[n++]);', '''  for(int j=0;j<debt.k;j++){
   int a=s.pos[debt.right[j]],b=s.pos[debt.left[j]];
   fill(omit[n]+a,omit[n]+b,1);
  }''')
rep('    by[j]=y->add(bits[j]);','    by[j]=omit[j][k]?0:y->add(bits[j]);')
rep('  if(!win.total)return;\n  auto p=repairToward(s.p);','''  if(!win.total&&!debt.k)return;
  debt.stuck=debt.k;debt.k=0;
  auto p=repairToward(s.p);''')
add(' double control=1.0;', ' double edgeFee=1e-4;')
rep('   if(mainPass&&shortlist)net.save(s,frac);','''   if(mainPass&&shortlist){
    net.save(s,frac);
    if(arcs){
     edgeFee=scale*(debt.base+debt.amount*pow(frac,2.1));
     debt.collect(s);
     if(!(iters&262143))debt.verify(s);
    }
   }''')
rep('     if(iters&&!win.total)++feasibleSamples;', '     if(iters&&!win.total&&!debt.k)++feasibleSamples;')
rep('  if(shortlist&&iters%GRate==0){','''  if(debt.k&&!(iters%debt.stride)){
   debt.proposeFix(s,rng,m);
  }else if(shortlist&&iters%GRate==0){''')
rep('  if(soft){\n   int old=win.before(m);','''  if(soft){
   int paid=debt.k&&!m.type?debt.fixes(s,m):0;
   d+=paid*edgeFee;
   int old=win.before(m);''')
rep('      hit++;++accepted;if(!win.total)offerBest(s);','''      hit++;++accepted;
      if(debt.k)debt.done(s);
      if(!win.total&&!debt.k)offerBest(s);''')
cut('    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(', '   applyMove(s,m);\n   win.update(s,m,diff);', '''    if(!m.type&&!debt.k&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){
     accepted++;if(!win.total)offerBest(s);continue;
    }
    if(m.type||fraction>debt.limit||!debt.cross(s,m,paid,d+coin-pressure*diff,edgeFee))continue;
   }
''')
rep('  accepted++;\n  if(!win.total&&(d>0||soft||price!=1.0)', '''  accepted++;
  if(debt.k)debt.done(s);
  if(!win.total&&!debt.k&&(d>0||soft||price!=1.0)''')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',''' if(mainPass)fprintf(stderr,"OWED %d %d %d %lld %lld %lld %d %d\\n",debt.n0,debt.direct,debt.escapes,debt.total,debt.restores,debt.stuck,debt.calls,debt.max0);
 debt.verify(s);''')
