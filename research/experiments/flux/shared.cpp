#include "common.inc"
#include "assign.inc"
#include "archive.inc"
#include "shared.inc"
#include "global2.inc"
int main(){
 double limit=realvar("ROUTE_TL",4.70);
 readAll();preprocess();model.setup();nearList.build();
 V p=smithStart(0);offer(p);
 if(p.empty())return 1;
 int mode=integer("MODE",0);
 if(n>1&&mode==0)destroyer.run(limit*.957,p);
 else if(n>1&&mode<=2)pool.run(limit*.957,p);
 else if(n>1)engine.search(p,planOf(p).next,limit*.957);
 if(winner.empty()&&n>1)engine.search(p,planOf(p).next,limit);
 archive.apply(limit*.994);
 fprintf(stderr,"archive %d %.7f\n",archive.count,archive.benefit);
 fprintf(stderr,"stats %d %d %d %d %.6f %.6f %d %d %.6f %.6f %.6f %d\n",pool.generated,pool.children,pool.admitted,pool.repairs,pool.worstTime,points(pool.initial),destroyer.passes,destroyer.accepted,destroyer.solverTime,points(destroyer.initial),points(record),engine.chosen);
 finish();
}
