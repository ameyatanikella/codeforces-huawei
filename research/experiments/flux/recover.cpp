#include "common.inc"
#include "assign.inc"
#include "archive.inc"
#include "pulse.inc"
#include "global3.inc"
int main(int argc,char**argv){
 readAll();preprocess();model.setup();nearList.build();
 vector<V> routes;
 for(int j=1;j<argc;j++){
  FILE*f=fopen(argv[j],"r");V v(n);
  for(int&q:v){if(fscanf(f,"%d",&q)!=1)abort();--q;}fclose(f);
  if(objective(v)<-1.e10)abort();routes.push_back(v);offer(v);
 }
 double initial=points(record);V original=winner;
 int mode=integer("MODE",1),rounds=0,changed=0,legal=0;
 double before=sec(),stop=before+realvar("ROUTE_TL",.8);
 if(mode==0){
  destroyer.run(stop-.01,original);
 }else{
  for(auto&v:routes)pool.add(v);
  while(sec()<stop-.006){
   V start=winner;auto h=planOf(start);
   if(mode==1||mode==2){
    auto donor=routes[dice(routes.size())];if(donor==start&&routes.size()>1)donor=routes[(rounds+1)%routes.size()];
    if(mode==1){
     h=pool.eax(start,donor);
     auto old=planOf(start);
     for(int k=0;k<n;k++)h.rank[k]=(h.rank[k]+old.rank[k]*2)/3;
     start=decode(h,.09,.8,.06,.28,&winner);
    }else{start=pool.link(start,donor);h=planOf(donor);}
   }else if(mode==3){
    model.solve(h,&winner,.12+.2*dice.u(),.85+.14*dice.u(),false);
    auto old=planOf(winner);
    for(int k=0;k<n;k++)h.rank[k]=(h.rank[k]+old.rank[k]*20)/21;
    start=decode(h,.09,.84,.05,.4,&winner);
   }
   if(start.empty())start=winner;
   legal++;changed+=start!=winner;
   engine.search(start,h.next,min(stop-.004,sec()+.048),.5);
   rounds++;
  }
 }
 archive.apply(stop+.1);
 fprintf(stderr,"%.10f %.10f %d %d %.5f %.6f\n",initial,points(record)-initial,rounds,changed,sec()-before,archive.benefit);
 finish();
}
