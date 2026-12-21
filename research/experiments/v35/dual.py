code=Path('project.inc').read_text().replace('sep[506],','')
rep('static State stash',code+'\nstatic State stash')
rep('bool project(const State&s,int width,double stop){\n if(s.F()<BEST_F-.0001)return false;', '''bool project(State&s,int width,double stop,WindowPenalty&w,double pressure,double mu,double gain,int mode){
 double now=s.F();
 if(now<BEST_F-.002)return false;''')
rep(' if(s.F()+dp[t]<=BEST_F+1e-12)return false;',''' if(now+dp[t]<=BEST_F+1e-12&&dp[t]+pressure*w.total<0&&!mode)return false;''')
cut(' if(result.cost>B||result.F()', 'static State stash',''' if(result.cost>B||!validOrder(q))return false;
 if(result.F()>BEST_F+1e-12){
  ++records;valueP+=(exp(result.F())-exp(BEST_F))*100/U;
  offerBest(result);
 }
 double delta=result.F()-now-(mu-1)*(result.cost-s.cost)*INV_B;
 if(delta+pressure*w.total>0){
  s=std::move(result);w.total=0;w.init(s);
  return true;
 }
 if(mode){
  while(t){t=prev[t];}
  // Recover the price of each constraint from the cheapest chosen
  // repair covering it. Do not alter the true route objective.
  for(int k=dp[n+1]>dp[n]?n+1:n;k>0;k=prev[k])if(turn[k]){
   int l=prev[k];int count=w.prefix[k-1]-w.prefix[l];
   double loss=dp[l]-dp[k];
   for(int j=l;j<k-1;j++)if(w.D[j]){
    int &mult=w.multiplier[s.p[j]];
    if(loss>pressure*count*gain)mult=min(40,mult+mode);
   }
  }
  w.init(s);
  for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  w.total=w.prefix[N];
 }
 return false;
}
'''.replace('  while(t){t=prev[t];}\n',''))
rep(' double fraction=0;', ''' const int wd=atoi(envs("WD","40")),modeD=atoi(envs("DUAL","2")),mask=(1<<atoi(envs("LOGP","15")))-1;
 const double costP=atof(envs("PR","1.2"));
 double fraction=0;''')
rep('    double u=frac/stopsoft;', '''    if(frac>.42&&win.total&&!(iters&mask))
     project(s,wd,deadline,win,pressure,price,costP,modeD);
    double u=frac/stopsoft;''')
rep(' closeWindows();\n offerBest(s);',' fprintf(stderr,"%d %d %d %g %ld\\n",projections,paths,records,valueP,iters);\n closeWindows();\n offerBest(s);')
