from pathlib import Path
s=Path('base.cpp').read_text()
s=s.replace('static bool propose(',Path('gap.inc').read_text()+'\nstatic bool propose(')
s=s.replace(' const bool adapt=', ''' radius=atoi(envs("LEN","8"));ratioH=atoi(envs("PROB","6"));debtH=atof(envs("DEBT",".045"));
 int each=atoi(envs("EACH","256"));
 double rateH=atof(envs("RATE","1")),stopH=atof(envs("SOFT",".85"));
 const bool adapt=''')
s=s.replace(' if(mainPass){\n  recent.count',''' if(mainPass){
  for(int u=0;u<N;u++)for(int j=0;j<4;++j)favF[u][j]=favB[u][j]=1;
  recent.count''')
s=s.replace('    if((iters&511)==0){', '''    if(!(iters&(each-1))){
     int p=(iters/each*7)%N;
     for(int k=0;k<7;k++)ends(s,(p+k)%N);
    }
    if((iters&511)==0){''')
s=s.replace('  int a1=sd?x+1:', '''  if(shortlist&&int(r2>>60)<ratioH){
   int k=(0x00010203>>((r2>>53&3)*8))&3;
   if((r2>>56)&1)k=0;
   gap=sd?favF[s.p[y]][k]:favB[px][k];
  }
  int a1=sd?x+1:''')
s=s.replace('double target=(shortlist?', 'double target=(mainPass?rateH:1)*(shortlist?')
s=s.replace('double u=frac/0.85;', 'double u=frac/stopH;')
s=s.replace(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr," %ld/%ld",accepted,iters);\n BADN=0;\n}')
Path('lab.cpp').write_text(s)
