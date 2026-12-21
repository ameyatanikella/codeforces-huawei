  vector<int> candidate;
  if(who>=0){
   int ids[M];int a=who;
   for(int k=lastK;k>=0;--k){auto z=route[k][a];ids[k]=z.job;a=z.father;}
   auto p=s.p;
   a=rev?r:l;
   for(int k=0;k<=lastK;k++){
    auto&z=job[ids[k]];
    if(rev){for(int v=z.to-1;v>=z.at;--v)p[--a]=s.p[v];}
    else for(int v=z.at;v<z.to;++v)p[a++]=s.p[v];
   }
   if(rev){
    for(int h=edge;h>0&&a>0;h=net.e[h].prev)p[--a]=net.e[h].job;
    if(a)abort();
   }else{
    for(int h=edge;h>0&&a<N;h=net.e[h].next)p[a++]=net.e[h].job;
    if(a!=N)abort();
   }
   if(!validOrder(p))abort();
   State tmp;tmp.init(p);
   double check=tmp.Gi*net.slope0-tmp.Ei*.000002;
   for(int k=0;k<N;k++)check-=tmp.PO[k]*PIN[p[k]]*INV_B;
   if(abs(check-anchor-top)>1e-8)abort();
   candidate.swap(p);extensions++;
  }
