from pathlib import Path
import sys
s=Path(sys.argv[1]+'.cpp').read_text()
i=s.index('#if defined(_WIN32) || defined(MOCK_WIN)')
s=s[:i]+'''static double elapsed(){return (clock()-CPU_START)*1./CLOCKS_PER_SEC;}
'''+s[s.index('struct RNG{'):]
s=s.replace('   anneal(cur,rng,','   fprintf(stderr,"start %.3f K %d warm %.2f ",elapsed(),gd.K,WARM);anneal(cur,rng,').replace('purse.reset();closeWindows();','fprintf(stderr,"it %ld ",iters);purse.reset();closeWindows();').replace(' fputs(buf.c_str(),stdout);',' fprintf(stderr,"end %.3f\\n",elapsed());fputs(buf.c_str(),stdout);')
Path(sys.argv[1]+'_cpu.cpp').write_text(s)
