from release5 import *
from r4check import original as raw4
from cpu import cpumany
def r4():
 z=raw4()
 # Specialize the documented defaults. No environment knobs in releases.
 z=section(z,'static int G_MODE=', 'static int N,MAT_S=', '')
 z=section(z,'   if(G_MODE==1','   unsigned e=junction[u*MAT_S+v];','')
 z=section(z,'     if(G_MODE){for(int i','    if(!(iters&4095))edgepick.rebuild(s);','    }\n')
 z=section(z,'    if(G_MODE){int nl[','   if(soft&&(!FV_invQG','   }\n')
 z=replace(z,' _stallCnt=0;_stallBest=BEST_F;fill_n(_lastSucc,N,-1);fill_n(_edgeAge,N,0);','')
 z=replace(z,' load4b();','')
 z=replace(z,'R_NOREP||','')
 z=replace(z,'!R_NODEAD&&','')
 var='F_MK=4 F_GR=256 R_LAY=12 R_TEND=0.055 R_T0=0.38 R_ORIG=0.039 R_LIM=0.34 R_FADE=0.075 R_W_R=0.82 R_NK=30 R_SK=5 R_CSRET=2'.split()
 for x in var:
  a,b=x.split('=')
  assert a in z,a
  z=z.replace(a,b)
 assert '_stallCnt' not in z and 'G_MODE' not in z
 return strip_unused(z)
def on4(z,mode=None):
 z=field(z,mode)
 z=z.replace('junction[u][v]','junction[u*MAT_S+v]')
 z=replace(z,'   relief.rebate[u][v]-=penalty;','')
 z=replace(z,'FV[u][v]-=penalty;','FV[u*MAT_S+v]-=penalty;')
 return z
def harbor(z,mode=None):
 z=replace(z,'struct Reply{',('static int hm=0;' if mode==None else 'static constexpr int hm='+str(mode)+';')+'\nstruct Reply{')
 if mode==None:z=replace(z,' propagateWindows();',' hm=atoi(envs("TRIAL","0"));propagateWindows();')
 # Reevaluate reduced values after the exact rebate, then use the rank
 # as a prior. Preserve online learning for the particular endpoints.
 z=replace(z,'    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});','''    double wa=weak(xi,yj),wb=weak(xj,yk),wc=weak(xk,yi);
    double opt=max({wa,wb,wc});''')
 z=replace(z,'    if(depth){\n     int x=xi,y=yj;', '''    if(hm&16384){
     double med=wa+wb+wc-opt-min({wa,wb,wc});
     if(relief.strength){
      wa-=relief.reb(xi,yj);wb-=relief.reb(xj,yk);wc-=relief.reb(xk,yi);
     }
     double high=max({wa,wb,wc}),middle=wa+wb+wc-high-min({wa,wb,wc});
     double pred=.118*opt+.043*med+.344*high-.175*middle-.009*price*INV_B*h.dC+.019*bonus+(hm&131072?0.:.078)*scal;
     estimate+=(hm&262144?.55:1.)*(pred-estimate);
    }
    if(depth&&!(hm&65536)){
     int x=xi,y=yj;''')
 z=replace(z,'  bool accept=key>=boundary;', '''  if(hm&32768){
   double adjusted=h;
   if(relief.strength){
    auto back=[&](int i,int j){return i<0||j>=N?0.:relief.reb(s.p[i],s.p[j])/scal;};
    adjusted=max({d0-back(a-1,b),d1-back(b-1,c),d2-back(c-1,a)});
   }
   double tip=relief.add(s,m)/scal;
   double merit=q-.55*bump/scal-.41*h-.215*g+.295*max({p0,p1,p2})+1.255*adjusted
       +.14*m.dC*price*INV_B/scal+.28*tip+.131*(c-a<=4)+.071*(b-a==1||c-b==1)
       -.09*(tick-deadTab.get(s.p[a],s.p[c-1])<timeoutR);
   key+=.33*(merit-.95-key);
  }
  bool accept=key>=boundary;''')
 z=replace(z,'if(frac>=location.next&&frac<.942){','if(!(hm&8192)&&frac>=location.next&&frac<.942){')
 z=replace(z,'     location.shade(frac);','     if(!(hm&8192))location.shade(frac);')
 z=replace(z,'tick-deadTab.get(x,y)<timeoutR)gain-=caution*scal;', 'tick-deadTab.get(x,y)<timeoutR)gain-=(hm&16384?.18:caution)*scal;')
 return z
def complete(mode=None):return harbor(on4(r4(),mode),mode)
if __name__=='__main__':
 from crossing import audit
 z=complete()
 print('len',len(z))
 if len(sys.argv)>1:
  many({'harborAud':audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))})
  cpumany({'harbor':z})
