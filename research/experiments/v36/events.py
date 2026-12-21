exec(open('rapid.py').read())
add('static State stash',inc('events'))
rep(' double fraction=0;', ' EventLoop ev;const double take=atof(envs("TAKE",".33"));double fraction=0;')
rep('   if(t>deadline)break;\n   double frac=(t-start)*invDur;fraction=frac;', '''   if(t>deadline)break;
   double frac=(t-start)*invDur;fraction=frac;''')
rep('    double target=factor*','    double target=(frac>=take&&soft?ev.target/max(1,ev.pace):1.)*factor*')
rep('    double goal=N*(1-exp(-kept*target*8192/N));','    double goal=N*(1-exp(-kept*target*8192/N));')
add('  extension=recovery/invT;', '''  if(soft&&fraction>=take){
   if(ev.propose(s,win,rng,price,pressure,1./invT,fraction)){
    ++accepted;if(!win.total)offerBest(s);
   }
   continue;
  }''')
rep(' BADN=0;\n}', ''' if(mainPass&&shortlist)fprintf(stderr,"EVENT %lld %lld %lld %lld %lld %lld %.4f\\n",ev.calls,ev.samples,ev.filtered,ev.root,ev.repaired,ev.changed,adj);
 BADN=0;
}''')
rep("ev.target/max(1,ev.pace)", "ev.target*max(1,ev.pace)")
rep('if(adapt&&iters&&(iters&8191)==0){','if(adapt&&iters&&(iters&(soft&&frac>=take?1023:8191))==0){\n    int batch=soft&&frac>=take?1024:8192;')
rep('double rate=(accepted-last)/8192.0;', 'double rate=double(accepted-last)/batch;')
rep('kept*target*8192/N','kept*target*batch/N')
rep('    if((iters&511)==0){','    if((iters&(frac>=take&&soft?255:511))==0){')
rep('int u=int((iters>>8)%N);','int u=int((iters>>8)%N);')
