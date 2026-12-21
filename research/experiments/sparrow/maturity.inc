// Count new successors still present after several complete batches.
// Track the original direction even when the search inverts the route.
// A removal and return on different snapshots starts a fresh spell.
struct Maturity{
 int mode=0,when=0;
 int last[505]{},birth[505]{},pool[16]{};
 double prior[16]{},bias=0.,total=0.,effect=0.,gained=0.;
 int starts=0,kept=0;
 double observe(const State&s,double frac,double goal){
  ++when;
  constexpr int cap=16;
  int fresh=0,alive=0;
  int wait=mode&1?1:mode&2?7:3;
  for(int i=0;i<N;i++){
   int u=s.p[mirrored?N-1-i:i],v=s.at(mirrored?N-2-i:i+1);
   if(when==1||last[u]!=v)last[u]=v,birth[u]=when,++fresh;
   alive+=birth[u]==when-wait;
  }
  pool[when%cap]=fresh;
  prior[when%cap]=goal/N;
  if(when<=wait+1)return 1.;
  int k=(when-wait)%cap;
  double n=pool[k],mean=prior[k];
  double den=1.+wait*mean;
  double expect=1./(den*den);
  if(mode&4)expect=pow(max(.01,1.-mean),wait);
  if(mode&8)expect=1./(1.+wait*mean);
  if(mode&16)n=goal;
  double step=mode&32?.06:.16;
  double x=log((alive+3.+.015*N)/(n*expect+3.+.015*N));
  double v=clamp(x,-.90,.90);
  bias+=step*(v-bias);
  double strength=mode&128?.85:mode&256?.23:.47;
  double weight=clamp((frac-(mode&512?.15:.32))*8.,0.,1.)*clamp((.97-frac)*7.,0.,1.);
  if(mode&1024)weight=clamp(frac*7.,0.,1.);
  double z=weight*(mode&64?-strength:strength)*bias;
  total+=x;effect+=z;gained+=n*expect;starts+=pool[k];kept+=alive;
  return exp(z);
 }
} maturity;
