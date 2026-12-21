from pathlib import Path
exec(open('base.py').read())
s=Path('release.cpp').read_text()
pre('static int tick,timeoutR;', '''static long opened,closed,records,blocked,failed,strict,ordinary,totalWin;''')
rep('if(tick-dead[x][y]<timeoutR)gain-=caution*scal;', 'if(tick-dead[x][y]<timeoutR){double last=gain;gain-=caution*scal;blocked+=last>best&&gain<=best;}')
rep('   dead[arg1][arg2]=tick;', '   ++failed;dead[arg1][arg2]=tick;')
pre('    if(fraction>=startCredit&&d+grant<=bump&&int((rng.s>>34)&15)<freq){','    bool delayed=d+grant<=bump;')
rep('     prevDepth=fraction>=origin?layers:0;', '''     if(delayed)opened++;else ordinary++;
     prevDepth=fraction>=origin?layers:0;
     double old=BEST_F,priorF=win.total?1e100:s.F();''')
rep('      ++accepted;if(!win.total)offerBest(s);', '''      ++accepted;if(!win.total)offerBest(s);
      totalWin++;
      if(delayed){
       ++closed;
       strict+=!win.total&&s.F()>priorF+1e-12;
       records+=BEST_F>old;
      }''')
pre(' BADN=0;\n}', ''' fprintf(stderr,"%ld %ld %ld %ld %ld %ld %ld %ld",opened,closed,strict,records,blocked,failed,ordinary,totalWin);''')
put('/tmp/ic27/trace.cpp')
