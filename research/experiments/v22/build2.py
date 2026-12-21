from pathlib import Path
s=Path('base.cpp').read_text()
s=s.replace('static void anneal(',Path('broken.inc').read_text()+'\nstatic void anneal(')
s=s.replace(' const bool adapt=', ''' const int maxErr=atoi(envs("ERR","4")),ticks=atoi(envs("TICKS","1"));
 double penalty=atof(envs("PEN","4.5")),until=atof(envs("UNTIL",".82"));
 int errors=0,samples=0;
 double debt=penalty;
 const bool adapt=''')
s=s.replace('if(!win.total)return;','if(!win.total&&!errors)return;').replace('  win.total=0;','  win.total=errors=0;')
s=s.replace('    if(u>=1.0)closeWindows();','''    if(u>=1.0)closeWindows();
    if(soft&&iters&&u<until){
     samples+=int(!errors);
     if((iters&8191)==0){
      if(ticks&&arcs)debt=clamp(debt+.16*(.22-samples/32.),penalty-1.9,penalty+2.0);
      samples=0;
     }
    }
    if(soft&&u>=until&&errors)debt=12.0;
    if(!soft){}
''')
s=s.replace('if(iters&&!win.total)++feasibleSamples;','if(iters&&!win.total)++feasibleSamples;')
s=s.replace('   double coin=rng.uni();', '''   double coin=rng.uni();
   double field=debt/invT;
   bool relax=arcs&&(errors||frac<.85*until);
   int change=0;
   if(errors){
    if(d*invT<-debt*min(errors,3)-14)continue;
    change=crossing(s,m);if(change+errors>maxErr)continue;
    d-=field*change;
   }''')
s=s.replace('   if(!(m.type?precedenceSwap(s,m):precedenceBlock(s,m)))continue;', '''   if(!errors){
    if(relax){
     change=crossing(s,m);
     if(change>maxErr||coin>=fastAccept((d-pressure*diff)*invT-debt*change))continue;
    }else if(!(m.type?precedenceSwap(s,m):precedenceBlock(s,m)))continue;
   }
   errors+=change;''')
s=s.replace('  if(!win.total&&(d>0','  if(!errors&&!win.total&&(d>0')
s=s.replace(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr," %ld/%ld",accepted,iters);\n BADN=0;\n}')
s=s.replace("double frac=(t-start)*invDur;", "frac=(t-start)*invDur;").replace("double debt=penalty;", "double debt=penalty,frac=0;")
Path('lab.cpp').write_text(s)
