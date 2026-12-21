#include "common.inc"
#include "assign.inc"
#include "local.inc"
int main(){
 readAll();preprocess();model.setup();nearList.build();
 double tl=realvar("ROUTE_TL",2);
 Plan h;model.solve(h);
 V p=decode(h,.012,.58,.08,0);
 double start=points(objective(p));
 auto z=engine.search(p,h.next,tl);
 fprintf(stderr,"start %.5f final %.5f steps %d trials %d sec %.5f\n",start,points(record),engine.chosen,engine.inspected,sec());
 finish();
}
