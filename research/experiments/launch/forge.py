exec((d/'thread.py').read_text())
s=s.replace('int marks[506][506],pass=0,','int locked[506][506],tabu=0;int marks[506][506],pass=0,')
s=s.replace('int skip=-1,solution=0,step=0;', 'int solution=0,step=0;')
s=s.replace('int ban[32];++pass;', 'int deadA[32][3],deadB[32][3];++pass;')
s=s.replace('if(marks[x][y]==pass||marks[z][t]==pass)continue;', '''if(marks[x][y]==pass||marks[z][t]==pass||locked[x][t]>pass)continue;''')
s=s.replace('if(marks[m][n]==pass)continue;', '''if(marks[m][n]==pass||locked[z][n]>pass||locked[m][y]>pass)continue;''')
s=s.replace('   if(maxClose>peak){','''   auto remember=[&](Move h){
    int k=0;for(int i:{h.a,h.b,h.c+1}){
     deadA[step][k]=lhs(s,i);deadB[step][k++]=rhs(s,i);
    }
   };
   auto commit=[&](Move h,int cost){
    remember(h);
    for(int j=0;j<=step;j++)for(int i=0;i<3;i++)locked[deadA[j][i]][deadB[j][i]]=pass+tabu;
    turn(s,w,h,cost);moves+=step+1;return true;
   };
   if(maxClose>peak){''')
s=s.replace('turn(s,w,close,closeCost);moves+=step+1;return true;', 'return commit(close,closeCost);')
s=s.replace('turn(s,w,chosen,cost);++step;', 'remember(chosen);turn(s,w,chosen,cost);++step;')
s=s.replace('  turn(s,w,alt,altCost);moves+=solution;return true;','''  for(int j=0;j<step;j++)for(int i=0;i<3;i++)locked[deadA[j][i]][deadB[j][i]]=pass+tabu;
  for(int i:{alt.a,alt.b,alt.c+1})locked[lhs(s,i)][rhs(s,i)]=pass+tabu;
  turn(s,w,alt,altCost);moves+=solution;return true;''')
s=s.replace('  prepareIncoming();initQ(10);','''  prepareIncoming();initQ(10);
  tabu=atoi(envs("TABU","25"));
  double last=atof(envs("LAST",".030"));
  int adjust=atoi(envs("ADJUST","1"));int old[505];
  double pulse=1.;int order=0;
  for(int j=0;j<N;j++)old[s.p[j]]=s.at(j+1);''')
s=s.replace('   ++level;','''   ++level;
   double f=(elapsed()-start)*elapsedRatio;int diff=0;
   for(int j=0;j<N;j++){
    int u=s.p[j];diff+=old[u]!=s.at(j+1);old[u]=s.at(j+1);
   }
   if(adjust&&level>1){
    double ratio=(diff+.01*N)/(N*(.04+.45*(1.-f)*(1.-f)));
    pulse=clamp(pulse*exp(clamp(-.18*log(ratio),-.22,.22)),.10,3.);
   }
   if(f>.1+.14*memory0.seen)memory0.update(s);
   for(int j=0;j<(N+5)/6;j++){
    rerank(s,order);if(++order==N)order=0;
   }
''')
s=s.replace('double fee=scale*(t>.86?4.:penalty*(.5+t));','double fee=scale*(t>.96?2.:penalty*(1.+6.*t*t*t));')
s=s.replace('if(path(s,w,cuts[i],pay,fee,scale*heat*(1.-t),r)){','''if(!(i&31))net.save(s,t);
    if(path(s,w,cuts[i],pay,fee,scale*pulse*(last+(heat-last)*(1.-t))*(.3+1.4*r.uni()),r)){''')
s=s.replace('   threader.build(cur,st,t0+atof(envs("TAKE",".055"))*TL);','''   threader.build(cur,st,.82*TL);''')
s=s.replace('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);','''   if(N<50)anneal(cur,rng,TL*.962,.7);''')
s=s.replace('envs("ALLOW",".035")','envs("ALLOW",".26")')
