exec(open("adjusted.py").read())
add("static bool chainStep",inc("forks"))
rep("   double frac=(t-start)*invDur;fraction=frac;","   double frac=(t-start)*invDur;fraction=frac;nowFrac=frac;")
add("  double bound=depth?-extension-limitR*scal:0.;","""  bool probe=samples&&depth&&depth==prevDepth&&!simulate&&((uint32_t(++seen)*2654435761U)%43==0);
  if(probe)numSamples=0;""")
rep("  double ceiling=depth?pruneR*scal:0.;","""  double ceiling=depth?pruneR*scal:0.;
  double floor0=bound;if(probe)bound-=.45*scal;""")
rep('    if(gain<=best)continue;\n    int x=s.p[L]', '    if(!probe&&gain<=best)continue;\n    int x=s.p[L]')
add('    if(gain<=best||!precedenceBlock(s,h))continue;',inc("forksrow"))
rep('bound=max(bound,best-ceiling);','if(!probe)bound=max(bound,best-ceiling);')
add('  if(more.b){',inc("forkscheck"))
rep('   dead[arg1][arg2]=tick;', '   if(!simulate)dead[arg1][arg2]=tick;')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',''' if(mainPass&&shortlist&&samples){fprintf(stderr,"PROBE %d %d %d %d %d %d %d\\n",seen,batches,rows,priorwins,bestwins,freewins,mult);fflush(samples);}''')
add('    if(gain<=best||!precedenceBlock(s,h))continue;', '    if(probe&&val-pressure*p<=floor0)continue;')
