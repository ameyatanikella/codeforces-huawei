    int j=n++;auto&c=pool[a];int i=c.job,e=c.groups;auto&t=y[j];t=x[c.src];
    route[k][j]={(short)c.src,(short)i,(short)e};t.value=c.raw;
    for(int h=i;h<e;h++)t.rem.del(h),t.due.del(job[h].deadline);
    t.tm+=e-i;t.last=e-1;t.hash=c.code;
   }
   swap(x,y);
  }
  calls++;
  if(best>=0){
   int ids[M],ix=owner,tot=0;
   for(int h=end0;h>id0;)ids[tot++]=--h;
   for(int k=best-1;k>=0;k--){
    auto z=route[k][ix];
    for(int h=z.stop;h>z.job;)ids[tot++]=--h;
    ix=z.father;
   }
   auto p=s.p;
   int a=rev?r-tot:l;
   for(int j=0;j<tot;j++)p[a++]=job[ids[rev?j:tot-1-j]].from;
   if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s),won++;
  }
 }
