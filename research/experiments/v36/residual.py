exec(open("preferences.py").read())
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',''' double offer[M][M],lost[W*(K+M/2+3)]={};
 double price0=atof(envs("CREDIT",".38")),choice=atof(envs("LINKS",".09")),ceiling=atof(envs("CLIP",".7"));
 int require=atoi(envs("BOUND","1"));
 void residue(int m){
  for(int i=0;i<m;i++){
   offer[i][0]=0;
   for(int j=0;j<m;j++){
    int x=min(i,j),y=max(i,j);
    auto&l=job[x];auto&r=job[y];
    bool legal=!require||(!r.pred.has(x)&&r.early+r.len<=l.late);
    double upside=legal?max(0.,(l.o*r.p-l.p*r.o)*(INV_B/unit)):0.;
    double a=max(0.,value[x][y]),b=legal?max(0.,value[y][x]):0.;
    double q=price0*min(ceiling,upside)+choice*min(1.,a+b);
    offer[i][j+1]=offer[i][j]+(i==j?0:q);
   }
  }
 }''')
rep('  int m=units;\n  Line*x=front','''  int m=units;residue(m);
  Line*x=front''')
rep('     if(i!=base){\n      Mask b=a&prefix(i);','''     double profit=t.rank+offer[k][m]-offer[k][k+1];
     {
      Mask b=a;''')
rep('       C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;', '''       profit-=offer[i][e]-offer[i][u];
       if(u<i){
        int w=min(e,i);
        C+=(pp[w]-pp[u])*z.o-(po[w]-po[u])*z.p;
       }''')
rep('     fit+=pref;','     fit+=pref+profit;')
rep('     counts[bin]++;cutbin[e]=bin;', '     lost[e]=profit;counts[bin]++;cutbin[e]=bin;')
rep('t.value=c.raw;','t.value=c.raw;t.rank=lost[a];')
