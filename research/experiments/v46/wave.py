"""Continuous moving subproblem. Cool the active part of one order before moving on."""
from common import *
def wave(s):
 s=sub(s,'static int oldP=',r'''struct Region46{
 int start=0,size=0,share=0;
 int step=atoi(envs("PERIOD","65536")),mode=atoi(envs("AREA","0"));
 double amp=atof(envs("WAVE",".36")),part=atof(envs("PART",".28")),when=atof(envs("WHEN",".32"));
 int rate=atoi(envs("SHARE","13")),off=-1,last=-1,dir=1;
 double change=1;
 void advance(const State&s,RNG&r,double frac,long iters){
  if(frac<when||frac>.968){share=0;change=1;return;}
  if(off<0)off=iters;
  int t=int(iters-off),epoch=t/step;
  if(last!=epoch){
   size=max(8,int(part*N));last=epoch;
   if(mode==1)start=r.range(N-size+1);
   else if(mode==2){
    int u=na?active[r.range(na)]:r.range(N);
    start=clamp(s.pos[u]-size/2,0,N-size);
   }
   else if(mode==3){
    int k=s.pos[BADA[r.range(max(1,BADN))]];
    start=clamp(k-size/2,0,N-size);
   }
   else{
    start+=epoch?dir*size*2/3:0;
    if(start<0)start=0,dir=1;
    if(start>=N-size)start=N-size,dir=-1;
   }
   share=rate;
  }
  change=exp(amp*(1.-2.*(t%step)/step));
 }
 int pick(const State&s,uint64_t a)const{
  int j=(uint64_t(uint32_t(a))*size)>>32;
  return s.p[start+j];
 }
} wave46;
static int oldP=''')
 for x in ['r','a']:
  find=' if(int('+x+'>>56&15)<activeP&&na)u=active'
  s=sub(s,find,' if(int('+x+'>>29&15)<wave46.share)u=wave46.pick(s,'+x+');\n else'+find)
 s=sub(s,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   if(mainPass&&shortlist)wave46.advance(s,pivotRng,frac,iters);
   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj)*wave46.change);''')
 return s
if __name__=='__main__':write('wave',counts(wave(base())))
