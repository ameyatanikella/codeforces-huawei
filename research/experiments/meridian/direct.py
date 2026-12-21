from build import *
def direct(z,mode=None):
 z=replace(z,'static bool retried;', '''static int directMode,directEvery;
static bool retried;''')
 z=replace(z,' int old=w.before(m);\n oldKey[depth]', ''' bool root=m.type==3;
 int old=root?0:w.before(m);
 oldKey[depth]''')
 z=replace(z,' int v=w.delta(s,m,old,no);\n if(v==w.forbidden)return false;\n turn(s,w,m,v);room-=v*pressure;', ''' int v=root?0:w.delta(s,m,old,no);
 if(v==w.forbidden)return false;
 if(!root)turn(s,w,m,v);
 room-=v*pressure;''')
 z=replace(z,' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};',''' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};
 if(root)cuts[0]=cuts[1]=cuts[2]=m.b;''')
 z=replace(z,'  inspect(k);\n  tails[depth]', '  if(!root||!t)inspect(k);\n  tails[depth]')
 z=replace(z,'  int trials=span?nextK:0;', '''  int trials=span?nextK:0;
  if(root){
   int ncut=directMode&8?10:5;
   limit=min(PREFN[u],ncut);n=min(nr[v],ncut);span=limit+n;
   trials=(directMode&16?6:4)*span;
  }''')
 z=replace(z,'    if(L==m.a&&D-1==m.c&&C==cuts[1])continue;', '    if(!root&&L==m.a&&D-1==m.c&&C==cuts[1])continue;')
 z=replace(z,' turn(s,w,inv,-v);cell={index,tide.at,budget};return false;', ''' if(!root)turn(s,w,inv,-v);
 cell={index,tide.at,budget};return false;''')
 z=replace(z,'struct Filter{', '''// A standing weak join is already a valid open-chain root.
// Compare random links under the current duals, then search both
// ends without paying for an extra speculative first rotation.
static bool directStep(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 int g=0;
 double top=-1e10;
 for(int k=0;k<(directMode&32?1:directMode&64?17:5);k++){
  int j=r.range(N-1);
  if(!k&&BADN&&!(directMode&128))j=min(N-2,s.pos[BADA[r.range(BADN)]]);
  int x=s.p[j],y=s.p[j+1];
  auto e=junction[x][y];
  double value=res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002;
  if(w.total)value+=pressure*(w.D[j]+w.D[j+1]);
  if(directMode&256)value-=trust[x]*scal*.008;
  if(value>top)g=j+1,top=value;
 }
 Move m;m.a=g-1;m.b=m.c=g;m.type=3;
 double coin=coins[r.next()&4095]/invT;
 prevDepth=layers;
 if(!chainStep(s,w,m,coin*(directMode&4?.5:1.),price,pressure,prevDepth))return false;
 tide.record(s);
 if(!w.total)offerBest(s);
 return true;
}
struct Filter{''')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n directMode='+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+';directEvery=directMode&1?32:directMode&2?256:96;')
 z=replace(z,'   if(soft&&frac>=archStart','''   if(soft&&frac>=(directMode&512?.13:.53)){
    for(int j=0;j<256/directEvery;j++)accepted+=directStep(s,win,rng,invT,price,pressure);
   }
   if(soft&&frac>=archStart''')
 return z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
if __name__=='__main__':
 from cpu import cpumany
 from crossing import audit
 z=direct(kagu())
 a=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if len(sys.argv)>1:
  cpumany({'direct':z})
  many({'directAud':a})
 else:print(len(z),len(a))
