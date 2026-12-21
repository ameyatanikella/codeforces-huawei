from build import *
def pricing(z,mode=None):
 z=replace(z,'static bool retried;',r'''// The walk already refunds part of an expensive new connection.
// A pending chain may get credit for the part it must still fix.
static int policy;
static double leftCredit,rootAllowance,minimumPrice,skipFrac;
static bool retried;''')
 z=replace(z,' weightR=.82;limitR=.50;', ''' policy=POLICY;
 weightR=.82;limitR=.34;'''.replace('POLICY',str(mode) if mode is not None else 'atoi(envs("TRIAL","0"))'))
 z=replace(z,'   layers=frac<.44?12:12;', '''   layers=12;
   leftCredit=(policy&1?.72:0.);
   limitR=(policy&2?.21:.34);
   skipFrac=(policy&4?1.:0.);
   minimumPrice=(policy&8?.92:1.);
   rootAllowance=(policy&16?.46:limitR);''')
 z=replace(z,'double bound=depth?-extension-limitR*scal:0.;','double bound=depth?-extension-(depth==prevDepth?rootAllowance:limitR)*scal:0.;')
 z=replace(z,'   if(rem+pressure*d<=bound)continue;\n   int p=w.delta', '''   if(rem+pressure*d<=bound)continue;
   if(skipFrac&&!w.freeAll){
    int minCharge=w.weight[L]*max(0,w.HIK[L]+D-C)+w.weight[C]*max(0,w.LOK[C]+C-L);
    if(rem+pressure*(d-minCharge)<=bound)continue;
   }
   int p=w.delta''')
 z=replace(z,'return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);', 'return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001)-leftCredit*relief.rebate[x][y];')
 z=replace(z,' if(depth==prevDepth)retried=false;', ' if(depth==prevDepth)retried=false;')
 z=replace(z,'if(backup.b&&!retried)', 'if(backup.b&&!retried&&(!(policy&32)||depth+3>=prevDepth))')
 z=replace(z,'if(soft&&frac>=adjustAt){','if(soft&&frac>=adjustAt){')
 z=replace(z,'    if(frac>=.12&&frac<.959)relief.update(s,frac);','''    if(frac>=.12&&frac<.959)relief.update(s,frac);''')
 z=replace(z,'  strength=.855;', '  strength=.855*minimumPrice;')
 z=replace(z,'struct Relief{','static double minimumPrice;\nstruct Relief{')
 z=z.replace('leftCredit,rootAllowance,minimumPrice,skipFrac','leftCredit,rootAllowance,skipFrac')
 z=replace(z,' int trials=span?nextK:0;', ' int trials=span?((policy&64)&&depth<prevDepth?20:nextK):0;')
 z=replace(z,' const double curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=.058;', ' const double curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=.075;')
 return z
def anchor(z):
 z=replace(z,'static bool retried;',r'''// Track the first open link, and how quickly the sequence has
// improved the priced margin. Stop expanding branches returning to the
// same unresolved connection with a lower margin.
static int lastTail[505][505],atRoute;
static float lastMargin[505][505];
static bool retried;''')
 z=replace(z,'if(depth==prevDepth)retried=false;', 'if(depth==prevDepth)retried=false,atRoute++;')
 z=replace(z,'int limit=min(PREFN[u],stepK);', '''int limit=min(PREFN[u],stepK);
  if(policy&128){
   auto &t=lastTail[u][v];auto &f=lastMargin[u][v];
   if(t==atRoute&&f>room+.01*scal)limit=-1;
   else t=atRoute,f=room;
  }
  if(limit>=0){''')
 z=replace(z,' Move inv;inv.a=m.a;', ' }\n Move inv;inv.a=m.a;')
 return z
if __name__=='__main__':
 z=anchor(pricing(kagu()))
 if len(sys.argv)>1:compile_one('pricing',z)
 else:print(len(z))
