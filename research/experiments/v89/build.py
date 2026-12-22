from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('static LinkHistory recent;', '''static LinkHistory recent;
struct Times{
 int mode=atoi(envs("MODE","0")),rate=atoi(envs("RATE","1")),n=0;
 int slot[4]={};
 double high[4]={},debt=atof(envs("DEBT","1")),premium=atof(envs("PREM","1"));
 int opt[4][505];
 void record(const State&s,double cost,double miss){
  double f=s.F()-debt*miss-premium*cost*s.cost*INV_B;
  ++n;
  for(int b=0;b<4;b++){
   int mask=(rate<<(mode==0?2*b+2:mode==1?b+2:5))-1;
   if(n==1||((n-1)&mask)==0||f>high[b])high[b]=f,copy_n(s.p.data(),N,opt[b]);
   if(n==1||!(n&mask)){
    int col=4*slot[b]+b;
    for(int i=0;i<N;i++)recent.next[opt[b][i]][col]=i+1<N?opt[b][i+1]:-1;
    slot[b]=(slot[b]+1)&3;
   }
  }
  if(n==1){
   for(int u=0;u<N;u++)for(int i=4;i<16;i++)recent.next[u][i]=recent.next[u][0];
  }
  recent.count=16;
 }
};''')
s=s.replace(' State peak;', ' static Times clocked;State peak;')
a=s.index('     double f=s.F();\n     if(f>high)')
b=s.index('    }\n\n    if((iters&511)',a)
s=s[:a]+'''     clocked.record(s,price-1,pressure*win.total);
'''+s[b:]
Path('research/sources/former_names/solver_v89.cpp').write_text(s)
