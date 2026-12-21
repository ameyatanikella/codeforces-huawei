"""Measure temporary loss after subtracting the credit a route already
receives on that edge. Score, feasibility and tentative repair gains
use the same data as before. Only continuation and screening change."""
from kagu import *
def residual(z,flag=None):
 live=flag is None
 def sub(a,h):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,h)
 def gate(m):return f'(srMode&{m})' if live else str(int(bool(flag&m)))
 def add(before,bit,s):
  if live:sub(before,'if('+gate(bit)+')'+s+'\n  '+before)
  elif flag&bit:sub(before,s+'\n  '+before)
 head='static int srMode;\nstatic ll carryTries=0,credits=0,altered=0,discounted=0,expanded=0,chains=0,scored=0;\n' if live else ''
 if live:
  sub(' propagateWindows();',' propagateWindows();srMode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"sorrel %ld %ld %lld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,carryTries,credits,altered,discounted,expanded,chains,scored);purse.reset();closeWindows();''')
  sub('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     ++chains;
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      ++scored;''')
  sub(' if(depth==prevDepth)retried=false;',' ++expanded;\n if(depth==prevDepth)retried=false;')
 head+='''// Only the outstanding cost of a provisional link can be
// recouped by replacing it later.
static inline double remainingCredit(int x,int y){
 if(!relief.strength)return 0.;
 return relief.rebate[x][y]*(HALF?.5:NEG?-.5:1.);
}
'''.replace('HALF',gate(8)).replace('NEG',gate(16))
 sub('static bool retried;',head+'static bool retried;')
 add('if(z<low)g=k,low=z;',2,'z+=remainingCredit(x,y);')
 if live or flag&1:
  line='    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});'
  alt='''    double w0=weak(xi,yj),w1=weak(xj,yk),w2=weak(xk,yi);
    double opt=max({w0,w1,w2});
    if(ACTIVE&&relief.strength){
     double q0=remainingCredit(xi,yj),q1=remainingCredit(xj,yk),q2=remainingCredit(xk,yi);
     double orig=opt;
     opt=max({w0-q0,w1-q1,w2-q2});
     TRACK
    }'''.replace('ACTIVE',gate(1))
  alt=alt.replace('TRACK','''++credits;
     altered+=opt!=orig;
     discounted+=gain+min(ceiling,weightR*orig)>(branch?second:best)&&gain+min(ceiling,weightR*opt)<=(branch?second:best);
     if(srMode&16384){
      if(!(srMode&16)&&(opt>orig+1.e-12||orig-opt>relief.strength*relief.limit+1.e-7))abort();
      if((srMode&16)&&opt<orig-1.e-12)abort();
     }''' if live else '').replace('     double orig=opt;','     double orig=opt;'if live else '')
  sub(line,('    ++carryTries;\n'if live else '')+alt)
 if live or flag&4:
  old='return res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002;'
  sub(old,'return res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002-('+gate(4)+'?remainingCredit(x,y):0.);')
 if live or flag&32:
  old='return (res[x]+bid[y]-(q&524287)*.001*s.invQG+(q>>19)*.000002)/scal;'
  sub(old,'return (res[x]+bid[y]-(q&524287)*.001*s.invQG+(q>>19)*.000002-('+gate(32)+'?remainingCredit(x,y):0.))/scal;')
 if live or flag&64:
  sub('  double bound=depth?-extension-limitR*scal:0.;','  double bound=depth?-extension-('+gate(64)+'?.34:limitR)*scal:0.;')
 if live or flag&128:
  sub('    gain+=min(ceiling,weightR*opt);','    gain+=min(ceiling,('+gate(128)+'?1.:weightR)*opt);')
 assert z.count('{')==z.count('}')
 return z
def bustard():return residual(kagu(),1)
def woodpecker():return residual(kagu(),1|2|4|8|32)
def kingbird():return residual(kagu(),1|2|128)
if __name__=='__main__':
 for nm in sys.argv[1:]or ['sorrel']:
  z=residual(kagu())if nm=='sorrel'else globals()[nm]()
  print(nm,len(z),flush=True)
  if nm!='sorrel':assert 'srMode'not in z and 'carryTries'not in z
  if 'inspect'not in os.environ:
   if nm=='sorrel':(b/'sorrel.cpp').write_text(z)
   else:squeeze(nm,z,565,67400)
