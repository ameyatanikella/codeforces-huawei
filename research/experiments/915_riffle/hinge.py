from build import *
s=(d/'crowd.cpp').read_text()
def hinge(weight,length,prune):
 return s.replace('  int k=count++;\n  while(k&&key[k-1]<value){','''  // Rank the best compatible second edge after moving either side.
  if(i!=j&&i+1!=j&&PRUNE){
   double best=-1e30;
   for(int side=0;side<2;side++){
    for(int len=1;len<=LENGTH;len++){
     Move m;
     if(i<j){m.a=side?i+1:i-len+1;m.b=side?j:i+1;m.c=side?j+len-1:j-1;}
     else{m.a=j;m.b=side?j+len:i-len+1;m.c=i;}
     if(m.a<0||m.c>=N||m.b<=m.a||m.b>m.c)break;
     deltaBlock(s,m);
     double gain=(m.dGi*.001*s.invQG-m.dEi*.000002-m.dC*INV_B)*r;
     if(gain>best&&precedenceBlock(s,m))best=gain;
    }
   }
   value+=WEIGHT*clamp(best,-1.4,.5);
  }
  int k=count++;
  while(k&&key[k-1]<value){'''.replace('LENGTH',str(length)).replace('WEIGHT',str(weight)).replace('PRUNE',prune))
v={'hinge':hinge(1.7,3,'value>-5.'),'notch':hinge(.84,2,'abs(i-j)<100'),'spur':hinge(2.6,5,'abs(i-j)>12&&value>-3.')}
compile_cases(v,sys.argv[1:])
