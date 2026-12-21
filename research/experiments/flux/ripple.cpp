#include "common.inc"
#include "assign.inc"
#include "connected.inc"
#include "global.inc"
int main(){
 double limit=realvar("ROUTE_TL",4.70);
 readAll();preprocess();model.setup();nearList.build();
 V p=smithStart(0);offer(p);
 if(p.empty())return 1;
 int mode=integer("MODE",0);
 if(n>1&&mode==0)destroyer.run(limit*.98,p);
 else if(n>1&&mode<=2)pool.run(limit*.98,p);
 else if(n>1)engine.search(p,planOf(p).next,limit*.98);
 if(winner.empty()&&n>1)engine.search(p,planOf(p).next,limit);
 fprintf(stderr,"stats %d %d %d %d %.6f %.6f %d %d %.6f %.6f %.6f %d\n",pool.generated,pool.children,pool.admitted,pool.repairs,pool.worstTime,points(pool.initial),destroyer.passes,destroyer.accepted,destroyer.solverTime,points(destroyer.initial),points(record),engine.chosen);
 finish();
}
