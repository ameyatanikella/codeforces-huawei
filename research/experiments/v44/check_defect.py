from replay import *
from defect import kernel
if __name__=='__main__':build(kernel(),'check_defect',r'''
 finder.prepare(s);
 double expected=finder.arcs(s.invQG,.5);
 auto test=[&](const State&t){
  double target=t.cost*INV_B-s.invQG*t.G+.002*t.E-finder.assign-expected;
  double lo=1,tot=0;
  for(int k=0;k<=N;k++){double w=finder.regret(t,k);lo=min(lo,w);tot+=w;}
  if(lo< -1.e-10||abs(tot-target)>1.e-9){
   fprintf(stderr,"mismatch %.14f %.14f %.14f\n",lo,tot,target);
   exit(3);
  }
 };
 test(s);
 long checked=0;
 for(int it=0;it<rep;it++){
  int j=rng.range(N-1),x=rng.range(N-j-1)+j+1;
  auto p=s.p;rotate(p.begin()+j,p.begin()+x,p.begin()+x+1);
  if(validOrder(p)){
   State u;u.init(p);test(u);checked++;
  }
 }
 fprintf(stderr,"check %ld\n",checked);
''')
