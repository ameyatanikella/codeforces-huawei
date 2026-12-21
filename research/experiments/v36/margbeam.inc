 struct Carry{U64 tag;ll amount,total;double actual;};
 Carry bins0[W],bins1[W];
 U64 signs[M];
 double inside[M],like[M][M],time0[505][M];
 int open=atoi(envs("EXT","1"));
 double force=atof(envs("POPULAR",".061")),place=atof(envs("SLOTS",".103"));
 ll closeCount=0,setsMatched=0,changed=0,extensions=0;
 double advanced=0;
 double startQuery(const State&s,bool rev,int l,int r,int m,Carry&begin){
  double score=0;
  U64 tag=0;
  for(int k=0;k<N;k++){
   int v=s.p[k];
   if(k<(rev?r:l))tag^=net.key[v];
   score+=net.arc(k?s.p[k-1]:N,v)-s.PO[k]*PIN[v]*INV_B;
  }
  begin={tag,rev?s.PP[N]-s.PP[r]:s.PO[l],rev?s.PO[N]-s.PO[r]:s.PP[l],0};
  if(rev){
   for(int k=N-1;k>=r;k--)begin.actual+=net.arc(s.p[k],k+1==N?N:s.p[k+1])-(s.PP[N]-s.PP[k+1])*O[s.p[k]]*INV_B;
  }else{
   for(int k=0;k<l;k++)begin.actual+=net.arc(k?s.p[k-1]:N,s.p[k])-s.PO[k]*PIN[s.p[k]]*INV_B;
  }
  for(int j=0;j<m;j++){
   auto&z=job[j];signs[j]=0;inside[j]=0;
   for(int k=z.at;k<z.to;k++){
    int v=s.p[k];signs[j]^=net.key[v];
    if(k>z.at)inside[j]+=net.arc(s.p[k-1],v)-(s.PO[k]-s.PO[z.at])*PIN[v]*INV_B;
   }
   int v=z.from;
   for(int i=0;i<=m;i++){
    int u=job[i].last;
    like[i][j]=force*(rev?net.favorite[v][u]:net.favorite[u][v]);
   }
   for(int i=0;i<r-l;i++)time0[i][j]=place*net.nearby[rev?r-1-i:l+i][v];
  }
  return score;
 }
