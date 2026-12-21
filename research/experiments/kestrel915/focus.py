from learn import *
def focus(z):
 # A local reheating schedule covering all parts of the path, with
 # migration through live weak edges. Keep a single feasible record.
 z=change(z,'static int oldP=2,GAP=6,coalP=3;', '''struct Focus{
 int anchor=-1,rad=0,until=0;
 double boost=0;
 void step(const State&s,RNG&r,int t,double f){
  if(t<until||f<.24||f>.94){if(f>.94)boost=0;return;}
  until=t+8192*max(2,N/100);
  int u=r.range(N);
  if(BADN&&r.range(4))u=BADA[r.range(BADN)];
  anchor=u;rad=max(12,N/7);
  boost=.22+.14*f;
 }
 double heat(const State&s,int i,int j)const{
  if(!boost)return 1.;
  int h=s.pos[anchor];
  int d=min(abs(h-i),abs(h-j));
  return 1.+boost*(d<rad?.78:-.59);
 }
} focus0;
static int oldP=2,GAP=6,coalP=3;''')
 z=change(z,'    if((iters&8191)==0)updateCoalitions(s,rng);','''    if((iters&8191)==0){
     updateCoalitions(s,rng);
     focus0.step(s,rng,iters,frac);
    }''')
 z=change(z,'   // The widening gate controls work only.', '''   if(!m.type)coin*=focus0.heat(s,m.a,m.c);
   // The widening gate controls work only.''')
 return z
def couple(z):
 # When one side of a cut pair is not a viable transplant, price
 # the other side before throwing away the arc.
 z=change(z,' if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)return false;', ''' int r0=WindowPenalty::distance(v,i-(i>j)),l0=WindowPenalty::distance(u,j-(i<=j));
 if(min(l0,r0)>8)return false;
 if((side?r0:l0)>8)side=!side;
 if(l0==0&&r0==0&&(a&64)){
  ll q=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
  // Signed crosses for moving either endpoint by the same span.
  side=double(O[v]+O[u])*p<double(PIN[v]+PIN[u])*q;
 }''')
 return z
def adaptive(z):
 # Estimate the fraction of independently mobile vertices in the current order.
 return change(z, 'double space=clamp((freedom*N/(N+arcs)-.04)*2.1,0.,1.);','''static double space=0;
    if(!(iters&32767)){
     double v=0;
     for(int i=0;i<N;i++){
      int l=lo[i],h=hi[i];
      for(int x:pred[i])l=max(l,s.pos[x]+1);
      for(int x:succ[i])h=min(h,s.pos[x]-1);
      v+=max(h-l,0);
     }
     space=clamp((v/(N*N)-.08)*1.54,0.,1.);
    }''').replace(' double span0=0.;\n for(int i=0;i<N;i++)span0+=hi[i]-lo[i];\n double freedom=span0/(N*N),fade=.058;', ' double fade=.058;')
if __name__=='__main__':
 for name in sys.argv[1:]:
  method,_,label=name.partition(':')
  z=base()
  for k in method.split('_'):z=globals()[k](z)
  build(label or method,z,bool(label))
