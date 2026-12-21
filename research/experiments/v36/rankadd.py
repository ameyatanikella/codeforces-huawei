def mean_cut():
    add(" void frequencies(){",''' double position[505],reach[505];
 int power0=atoi(envs("EXPONENT","1"));
 double window0=atof(envs("PRADIUS","4"));
 double part0=atof(envs("PRECENT",".15"));''')
    add('  for(int i=first;i<n;i++)for(int j=0;j<N;j++){','''  int a0=min(n-1,int(n*part0));
  int cnt=n-a0;
  for(int i=a0;i<n;i++)for(int j=0;j<N;j++){
   int a=p[i][j];position[a]+=j;reach[a]+=j*j;
  }
  for(int a=0;a<N;a++){
   double mu=position[a]/=cnt,v=max(0.,reach[a]/cnt-mu*mu);
   double z=1./(v+window0*window0);
   reach[a]=power0==0?1.:power0==1?sqrt(z):z;
  }''')
    rep('int tm,last;unsigned hash;double value,rank;', 'int tm,last;unsigned hash;double value,rank;double mass;')
    rep('   Mask pred,pref;' if '   Mask pred,pref;' in s else '  Mask pred,pref;', '  Mask pred,pref;double centroid,mass;')
    add(' void prepare(const State&s,RNG&rng,int l,int r,bool rev){',''' double weighted[505],masses[505];
 int pure=atoi(envs("LOCALPRIOR","0")),inspect=atoi(envs("RANKVERIFY","0"));
 double impact=atof(envs("IMPACT",".048")),ceiling=atof(envs("MAXCHARGE",".55"));
 double potential(int u,int k,bool rev,int l,int r){
  if(pure)return k;
  return rev?r-1-net.position[u]:net.position[u]-l;
 }
 double mass(int u){return pure?1.:net.reach[u];}''')
    add('  po[0]=pp[0]=pi[0]=0;', '''  weighted[0]=masses[0]=0.;
  for(int j=0;j<r-l;j++){
   int u=s.p[rev?r-1-j:l+j];
   weighted[j+1]=weighted[j]+mass(u)*potential(u,j,rev,l,r);
   masses[j+1]=masses[j]+mass(u);
  }''')
    add('   dueOrder[i]=i;', '''   z.centroid=weighted[pi[i+1]]-weighted[pi[i]];
   z.mass=masses[pi[i+1]]-masses[pi[i]];''')
    rep('  x[0]={prefix(m),prefix(m),0,m,0,0,0};', '  x[0]={prefix(m),prefix(m),0,m,0,0,0,0};')
    add('     if(fit<floor&&n>width/2&&h!=0)continue;', '''     // Difference in crossing burden against the incumbent at the same time.
     // It disappears when the path rejoins, and only ranks partial solutions.
     int now=at+z.len;
     double imbalance=t.rank+z.centroid-weighted[now]-(now-.5)*(t.mass+z.mass-masses[now]);
     if(inspect){
      double q=0;
      for(int jj=0;jj<r-l;++jj){
       int u0=s.p[rev?r-1-jj:l+jj];
       q+=((!tail.has(own[u0]))-(jj<now))*mass(u0)*(potential(u0,jj,rev,l,r)-(now-.5));
      }
      if(abs(q-imbalance)>1e-7)abort();
     }
     fit-=clamp(impact*imbalance,-ceiling,ceiling);''')
    add('    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;', '    t.rank+=z.centroid;t.mass+=z.mass;')
