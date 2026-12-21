from build import *
def arrival(z,mode=None):
 z=replace(z,'static bool retried;', '''// A chain need not stop at its first admissible repair.
// Pick a closure among the legal choices using either search prices
// or the real marginal fee. Optional extensions can recursively
// repair the remaining worst link, while preserving a legal fallback.
struct Finish{
 int mode;
 double threshold,temperature,credit;
 void init(int m){mode=m;}
 void set(double T,double frac){
  threshold=(frac<(mode&1?.25:.54)||frac>.97)?-1e3:(mode&2?1e3:mode&4?.75:2.2)*T;
  temperature=(mode&8?.85:mode&16?.31:0)*T;
  credit=(mode&32?.66:mode&64?.17:0);
 }
} arrive;
static bool retried;''')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n arrive.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));', '''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   arrive.set(1./invT,frac);''')
 z=replace(z,'  double second=best,credit=0.;','''  double second=best,credit=0.;
  Move route;
  double won=-1e10,roomLeft=0,late=0;
  int effect=0;
  bool have=false;''')
 z=section(z,'   if(gain>0){\n    if(tide.avoid(s,h,gain)', '   // Treat one transition', '''   if(gain>0){
    double score=gain-arrive.credit*bonus;
    if(arrive.temperature)score+=arrive.temperature*shock[(unsigned(31337*L+197*C+79*D)+unsigned(tide.at))&65535];
    if(score<=won||tide.avoid(s,h,gain)||!precedenceBlock(s,h))continue;
    route=h;won=score;roomLeft=val;effect=p;have=true;
    if(depth&&(arrive.mode&128)&&arrive.threshold>0)
     late=(arrive.mode&256)?gain*.42:min(gain,.48*extension);
    if(gain>=arrive.threshold)goto ready;
    bound=max(bound,arrive.credit||arrive.temperature?0.:gain);
    continue;
   }
   if(have)continue;
''')
 z=replace(z,'  if(more.b){\n   Reply::Trial','''  ready:
  if(have){
   auto done=reply.record(s,route,g);
   if(!late||!chainStep(s,w,route,roomLeft-late,price,pressure,depth-1))
    turn(s,w,route,effect);
   reply.write(done);
   return true;
  }
  if(more.b){
   Reply::Trial''')
 return z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
if __name__=='__main__':
 from cpu import cpumany
 from crossing import audit
 z=arrival(kagu())
 t=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if len(sys.argv)>1:
  cpumany({'arrival':z})
  many({'arrivalAud':t})
 else:print(len(z),len(t))
