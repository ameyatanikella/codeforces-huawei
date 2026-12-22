from pathlib import Path
s=Path('research/sources/former_names/solver_v39b.cpp').read_text()
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625,pt=0.; long triggers=0, success=0, won=0, step=0, pr=0;
 fprintf(stderr,"start %d %.6f %.6f %.6f\n",N,start,100*exp(BEST_F)/U,s.cost*INV_B);''')
s=s.replace('double frac=(t-start)*invDur;fraction=frac;', '''double frac=(t-start)*invDur;fraction=frac;
 if(frac>=pt){fprintf(stderr,"%.1f %.3f %.4f %.4f %.4f %d %.3f %ld %ld %ld %ld %ld %.4f %.2f\\n",pt,t,100*exp(BEST_F)/U,100*exp(s.F())/U,s.cost*INV_B,win.total,1e3/invT,iters,accepted,triggers,success,step,pressure*1000,adj);pt+=.1;}''')
s=s.replace('prevDepth=fraction','triggers++;prevDepth=fraction').replace('++accepted;if(!win.total)offerBest(s);','success++;++accepted;if(!win.total)offerBest(s);')
s=s.replace(' closeWindows();\n offerBest(s);',' fprintf(stderr,"end %.4f %.4f %ld %ld %ld %ld\\n",elapsed(),100*exp(BEST_F)/U,iters,accepted,triggers,success);\n closeWindows();\n offerBest(s);')
s=s.replace('    double preBF=BEST_F;', '    double preBF=BEST_F;fprintf(stderr,"trellis %.4f %.4f\\n",elapsed(),100*exp(BEST_F)/U);').replace('  State s=BEST.p.empty()?cur:BEST;','  fprintf(stderr,"band %.4f %.4f\\n",elapsed(),100*exp(BEST_F)/U);State s=BEST.p.empty()?cur:BEST;')
Path('bin/stride/profile.cpp').write_text(s.replace('%.6f\n",N,start','%.6f\\n",N,start'))
