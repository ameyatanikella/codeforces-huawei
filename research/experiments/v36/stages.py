# counters for timing-test arms only
add('static bool chainStep', 'static long long cc=0,ci=0,hit=0;')
rep(' int old=w.before(m);',' int old=w.before(m);cc++;ci+=depth==prevDepth;')
rep(' if(heat>.5&&N>=50)edgePrices',' cc=ci=hit=0;if(heat>.5&&N>=50)edgePrices')
rep('      ++accepted;if(!win.total)offerBest(s);','      hit++;++accepted;if(!win.total)offerBest(s);')
rep(' BADN=0;\n}', ''' if(mainPass&&shortlist)fprintf(stderr,"LOOP %ld %ld %lld %lld %lld %.5f\\n",iters,accepted,ci,cc,hit,elapsed()-start);
 BADN=0;
}''')
