"""Compare polish jobs after the same annealing trajectory. Log exact
best-so-far after the archive, Band, the last remerge and each polish."""
from foundry import *
def probe():
 z=roller()
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 sub('static void polish(State&s,double deadline){','static void polish(State&s,double deadline,int limit=8){')
 sub('a++)for(int len=1;len<=8;len++)for(int dir','a++)for(int len=1;len<=limit;len++)for(int dir')
 sub('int main(){','''static double pointOf(const State&u){
 if(u.p.empty()||!validOrder(u.p)||fullCost(u.p)>B||abs(scoreF(u.p)-u.F())>1.e-8)abort();
 return exp(scoreF(u.p))*100/U;
}
int main(){''')
 sub('   if(N>=25&&!BEST.p.empty()){','''   if(N>=25&&!BEST.p.empty()){
    double before=pointOf(BEST);''')
 sub('    buildNetEdges();\n    double preBF=', '''    double first=pointOf(BEST);
    buildNetEdges();
    double preBF=''')
 sub('    if(net.n&&BEST_F>preBF+','''    double band=pointOf(BEST);
    if(net.n&&BEST_F>preBF+''')
 i=z.index('   }\n  }\n  State s=BEST.p.empty()?cur:BEST;')
 j=z.index(' const vector<int>&out=',i)
 z=z[:i]+'''    State start=BEST,champion=BEST;
    int a=0;double totals[5],seconds[5];
    int order[]={0,1,2,3,4};
    if(rng.range(2))swap(order[0],order[1]);
    for(int kind:order){
     BEST=start;BEST_F=BEST.F();State s=start;
     double t=elapsed();
     if(kind==0||kind==1)polish(s,t+.018,kind==0?4:8);
     else if(kind==2)sealGaps(s,t+.015);
     else if(kind==3)polish(s,t+.060,4);
     else polish(s,t+.060,8);
     seconds[kind]=elapsed()-t;
     totals[kind]=pointOf(BEST);
     if(BEST.F()>champion.F())champion=BEST;
    }
    fprintf(stderr,"lapidary %d %.10f %.10f %.10f %.10f",N,before,first,band,pointOf(start));
    for(int k=0;k<5;k++)fprintf(stderr," %.10f %.7f",totals[k],seconds[k]);
    fprintf(stderr,"\\n");
    BEST=champion;BEST_F=BEST.F();
   }
  }
 }
'''+z[j:]
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 z=probe()
 p=b/'lapidary.cpp'
 if p.exists():assert z==p.read_text()
 else:p.open('x').write(z)
 print(len(z))
