from pathlib import Path
s=Path('research/sources/former_names/solver_freeprefix.cpp').read_text()
s=s.replace('static vector<int>assignment(', 'static double uDual[506],vDual[506];\nstatic vector<int>assignment(')
s=s.replace(' return p;\n}\nstatic vector<int>cycleCoverPath', ''' for(int i=0;i<n;i++)uDual[i]=-u[i+1],vDual[i]=-v[i+1];
 return p;
}
static vector<int>cycleCoverPath''')
assert 'uDual[i]=' in s
s=s.replace('  int nfix=0;', '''  int nfix=0;
  double urgency=atof(envs("URGENCY","0"));
  double scale=.002+100./max(1.,Qsum+s.G);''')
s=s.replace('  setup(s,rng);','''  setup(s,rng);
  if(getenv("DUAL")){
   int m=N+1;
   vector<double>table(m*m,-1e4);
   double slope=1./max(1.,Qsum+s.G);
   for(int i=0;i<N;i++){
    for(int j=0;j<N;j++)if(canBeAdj(i,j))table[i*m+j]=slope*sv(i,j)-.002*rv(i,j)-.15*tax[i][j];
    if(lo[i]==0)table[N*m+i]=0;
    if(hi[i]==N-1)table[i*m+N]=0;
   }
   assignment(table,m,-1.);
   for(int i=0;i<N;i++)res[i]=uDual[i],bid[i]=vDual[i];
  }''')
s=s.replace('  int beam=1;', '''  double decay[506]={};
  for(int k=0;k<N;k++)decay[k]=urgency*scale/(1.+k*.10);
  int beam=1;''')
s=s.replace('     double rank=val+', '     val+=decay[max(0,finish[v]-k)];\n     double rank=val+')
s=s.replace('   construct(s,rng,width,freeCount,price,i?unit*(.01+.15*rng.uni()):0,end);', '''   construct(s,rng,width,freeCount,price,i?unit*(.01+.15*rng.uni()):0,end);
   if(!all&&i==0)polish(s,min(end,elapsed()+.06));''')
Path('bin/freeprefix/dual.cpp').write_text(s)
