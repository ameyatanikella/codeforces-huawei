exec(open("post36base.py").read())
add(' void solve(State&s,double stop){', ''' float byArc[505][505]={},bySlot[505][505]={};
 double u=atof(envs("POPULAR",".053")),v=atof(envs("SLOTS",".037")),startFreq=atof(envs("AGE","0"));
 void frequencies(){
  int first=min(n-1,int(n*startFreq));
  if(!n)return;
  for(int i=first;i<n;i++)for(int j=0;j<N;j++){
   int a=p[i][j];if(j)byArc[p[i][j-1]][a]++;
   bySlot[j][a]++;
  }
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   byArc[i][j]=u*log1p(byArc[i][j]*200./(n-first));
   bySlot[i][j]=v*log1p(bySlot[i][j]*180./(n-first));
  }
 }
''')
add('     if(fit<floor&&n>width/2&&h!=0)continue;', '''     int f=job[v].last,h0=z.from;
     double pref=net.bySlot[rev?r-1-at:l+at][h0]+(rev?net.byArc[h0][f]:net.byArc[f][h0]);
     fit+=pref;''')
rep('  static Band w;w.apply(st,rng,t+TL);', '  net.frequencies();static Band w;w.apply(st,rng,t+TL);')
add('    static Band w;double now=BEST_F;', '    if(net.n)net.frequencies();')
