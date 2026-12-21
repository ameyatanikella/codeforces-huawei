"""Replay different final beam schedules from a fixed route."""
from front import base,here,change,root
from replay import stage,test
def beam(src):
    s=change(src,'     if(fit<floor&&n>width/2&&h!=0)continue;', '''     // Keep the current route in the beam so a new deviation can
     // begin at every depth, even after many earlier distractions.
     if(i==k&&tail.a==suffix.a&&tail.b==suffix.b)fit=low+2.;
     if(fit<floor&&n>width/2&&h!=0)continue;''')
    return s
def post():
    return ''' static Band b;
 for(double &d:shock){double u=(rng.range(1048576)+.5)/1048576.;d=-log(-log(u));}
 b.width=r;
 b.degree=9;
 if(f==4||f==7){b.fee=.38;b.noise=.085;b.cap=4;}
 if(f==5||f==8){b.degree=20;b.fee=.095;b.noise=.024;b.cap=6;}
 double t=elapsed();
 if(N>=50){
  if(f<6){
   fill_n(b.brk,N,1);
   for(int z=0;elapsed()<t+TL;z++){
    int n=min(N,46+rng.range(32)),off=rng.range(n/2);
    for(int i=-off;i<N&&elapsed()<t+TL;i+=n*2/3){
     int l=clamp(i,0,N-n);
     b.scan(s,rng,l,l+n,(z&1),t+TL);
     if(l+n==N)break;
    }
   }
  }else b.apply(s,rng,t+TL);
 }
'''
if __name__=='__main__':
    s=beam(test)
    s=s[:s.index(' double t=elapsed();',s.index('int f=atoi(envs("EXP"'))]+post()+s[s.index(' fprintf(stderr,"%.9f"'):]
    (stage/'polish.cpp').write_text(s)
