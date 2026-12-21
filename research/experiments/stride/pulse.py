inject('static inline bool fan(','''
// Local thermostats. Observe how frequently each job changes neighbors.
// Every block rotation leaves the set of cut endpoints invariant, so a
// move and its inverse see the same temperature until the next update.
static double tempJob[505],rateJob[505],levelJob;
static double powerJob=atof(envs("POW",".4")),memoryJob=atof(envs("MEM",".05")),hotJob=atof(envs("HOT",".48"));
static int localJob=atoi(envs("SIDE","0"));
static inline double multJob(const State&s,int a,int b,int c){
 if(levelJob==0)return 1.;
 auto w=[&](int x){return x<0||x>=N?1.:tempJob[s.p[x]];};
 return localJob? (w(a)+w(b)+w(c))/3.:(w(a-1)+w(b-1)+w(c-1)+w(a)+w(b)+w(c))/6.;
}''')
change('double coin=coins[b&4095]*th;', 'double coin=coins[b&4095]*th*multJob(s,i,j,w);')
change('for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1);','for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1),tempJob[i]=1.;')
change('int &h=hist[s.p[i]],v=s.at(i+1);changes+=h!=v;h=v;','''int u=s.p[i],&h=hist[u],v=s.at(i+1);changes+=h!=v;
     rateJob[u]+=memoryJob*((h!=v)-rateJob[u]);h=v;''')
inject('    double ratio=changes/(goal+.02);','''    if(soft&&frac>hotJob){
     levelJob=powerJob*min(1.,(frac-hotJob)*12.);
     double norm=0;
     for(int i=0;i<N;i++){
      double x=(rateJob[i]+.025)/(.025+goal/N);
      norm+=tempJob[i]=exp(levelJob*clamp(-log(x),-1.6,1.6));
     }
     for(int i=0;i<N;i++)tempJob[i]*=N/norm;
    }''')
change('double coin=carry>=0?carry:coins[rng.next()&4095]/invT;', 'double coin=carry>=0?carry:coins[rng.next()&4095]/invT*multJob(s,m.a,m.b,m.c+1);')
