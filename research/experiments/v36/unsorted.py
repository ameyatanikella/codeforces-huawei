exec(open('post36base.py').read())
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){', ''' ll novel=0,won0=0,near=0;
 double favor=atof(envs("BONUS","0")),ceiling0=atof(envs("MAXP","1.4"));
 int applyTo=atoi(envs("WHEN","0"));
 // Sum of reduced costs on the sorted unplaced pieces and their exit.
 // Removing a piece changes just its two neighbors.
 double splice(const Line&t,int i,Mask rem,int m)const{
  Mask left=rem&prefix(i),right={rem.a&~left.a,rem.b&~left.b};
  int v=right?right.first():m;
  double r=t.rank-value[i][v];
  if(left){
   int u=left.b?127-__builtin_clzll(left.b):63-__builtin_clzll(left.a);
   r+=value[u][v]-value[u][i];
  }
  return r;
 }
''')
rep('  double inv=INV_B/unit;ev/=unit;eta/=unit;', '''  int endMode=0;double baseBest=0;
  auto rest=[&](Mask rem,double v,int a,int k,int j,int i){
   if(!rem)return;
   double val=v+value[i][rem.first()];
   if(val<=high+1.e-12)return;
   ++near;
   while(rem){
    const Job&b=job[rem.pop()];
    if(a>b.late||a<b.early)return;
    a+=b.len;
   }
   ++novel;
   high=val;best=k;owner=j;id0=i;endMode=1;
  };
  double inv=INV_B/unit;ev/=unit;eta/=unit;''')
rep('      if(cost>high)high=cost,best=k,owner=j,id0=i;', '''      baseBest=max(baseBest,cost);
      if(cost>high)high=cost,best=k,owner=j,id0=i,endMode=0;''')
rep('     if(fit<floor&&n>width/2&&h!=0)continue;', '''     if(applyTo&&tail){
      double z0=splice(t,i,tail,m);
      double extra=z0+value[i][tail.first()];
      if(applyTo==2)rest(tail,d+z0,at+z.len,k,j,i);
      fit+=favor*clamp(extra,-ceiling0,ceiling0);
     }
     if(fit<floor&&n>width/2&&h!=0)continue;''')
rep('    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;', '''    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;
    t.rank=splice(x[c.src],i,t.rem,m);
    if(applyTo!=2)rest(t.rem,t.value+t.rank,t.tm,k,c.src,i);''')
rep('   auto p=s.p;\n   int a=rev?r-pi[best+1]:l;', '''   if(endMode){
    won0++;
    Mask rem=prefix(m);for(int k=0;k<=best;k++)rem.del(ids[k]);
    while(rem)ids[++best]=rem.pop();
   }
   auto p=s.p;
   int a=rev?r-pi[best+1]:l;''')
rep('   if(!validOrder(p))return;\n   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s),won++;','''   if(!validOrder(p))abort();
   State tmp;tmp.init(p);
   if(abs(high*unit-((tmp.Gi-s.Gi)*.001*s.invQG-.000002*(tmp.Ei-s.Ei)-(tmp.cost-s.cost)*INV_B))>2.e-8)abort();
   if(tmp.cost<=B&&tmp.F()>s.F()+1.e-12)s=tmp,offerBest(s),won++;''')
rep('w.calls,w.objects,w.length,w.joined,w.won','w.calls,w.near,w.novel,w.won0,w.won')
