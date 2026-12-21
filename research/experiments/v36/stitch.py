exec(open('indexed.py').read())
add('struct Trellis{',inc('gaps')+inc('gaps_exact'))
add('  fill_n(bits,r,0);fill_n(trace,r,0);','''  int mode=atoi(envs("RESET","1")),cycles=atoi(envs("REDO","1"));
  for(int i=0;i<n;i++){
   if(mode>=4){
    if(r>=M)abort();
    copy_n(p[i],N,p[r]);
    if(mode==4)projectTimes(p[r],N,-1);else bridgeTimes(p[r],N,1);++r;
   }
   for(int j=0;j<cycles;j++){
    if(mode==2||mode==3||mode==5)bridgeTimes(p[i],N,mode==3);
    else projectTimes(p[i],N,mode==4?1:mode);
   }
  }''')
