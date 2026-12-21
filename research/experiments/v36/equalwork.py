"""Fixed task-count measurement. Only the annealing part has a changed clock."""
exec(open('studyc.py').read())
rep(' double t=elapsed();\n   tick=1+timeoutR+int(iters>>10);', ''' double t=start+(deadline-start)*(iters/1572864.);
   tick=1+timeoutR+int(iters>>10);''')
rep('   if(t>deadline)break;\n   double frac=(t-start)*invDur;fraction=frac;', '   if(iters>=1572864||(!(iters&16383)&&elapsed()>4.4))break;\n   double frac=iters/1572864.;fraction=frac;')
cut('   cur=BEST.p.empty()?cur:BEST;\n\n   if(N>=50&&!BEST.p.empty()){',' const vector<int>&out=BEST.p.empty()?', '''  }
 }
''')
