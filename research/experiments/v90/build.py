from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace(' double nextMerge=.625;', ''' const int period=atoi(envs("PERIOD","65536")),ceiling=atoi(envs("CEIL","262144"));
 const double threshold=atof(envs("DIV",".5")),drift=atof(envs("DRIFT",".98"));
 int lastSave=0,adds=0;
 double nextMerge=.625;''')
a='''     if((iters&131071)==0){
      recent.save(peak);
      high=-numeric_limits<double>::infinity();
     }'''
b='''     if(!(iters&((recent.count<4?131072:period)-1))){
      int changes=0;
      if(recent.count>=4){
       int slot=(recent.slot+15)&15;
       for(int j=0;j<N;j++)changes+=recent.next[peak.p[j]][slot]!=peak.at(j+1);
      }
      if(recent.count<4||changes>N*threshold*(1-drift*frac)||iters-lastSave>=ceiling){
       recent.save(peak);lastSave=iters;++adds;
      }
      high=-numeric_limits<double>::infinity();
     }'''
assert a in s
s=s.replace(a,b)
s=s.replace(' BADN=0;\n}', ''' if(getenv("TRACE90"))fprintf(stderr,"%ld %ld %d\\n",iters,accepted,adds);
 BADN=0;
}''')
Path('research/sources/former_names/solver_v90.cpp').write_text(s)
