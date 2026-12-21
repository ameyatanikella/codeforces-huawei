from build import *
import os
code=(d/'ring.inc').read_text()
s=replace(base,'static void polish(',code+'\nstatic void polish(')
s=replace(s,' vector<pair<string,vector<int>>>seeds;\n vector<int>edf=',r''' if(const char*q=getenv("ORDER")){
  FILE*f=fopen(q,"r");vector<int>p(N);
  for(int&u:p){if(fscanf(f,"%d",&u)!=1)abort();--u;}fclose(f);
  State z;z.init(p);offerBest(z);
  double score=BEST_F;
  edgePrices(z.invQG);alternatives(z);
  double t=double(clock())/CLOCKS_PER_SEC;
  static Rings w;w.apply(z,1e8);
  double used=double(clock())/CLOCKS_PER_SEC-t;
  if(BEST_F<score||!validOrder(z.p)||fullCost(z.p)>B)abort();
  fprintf(stderr,"%.8f %.10f\n",used,BEST_F-score);
  for(int v:z.p)printf("%d ",v+1);puts("");return 0;
 }
 vector<pair<string,vector<int>>>seeds;
 vector<int>edf=''')
save('ringbench',s)
