"""Keep promising openings from rejected runs of third cuts. Modify the
offer only. All exact prices and legal checks still run on the choice."""
from workshop import *
def adapt(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 h=z.index('static inline bool fan(');k=z.index('// For an attempted exchange',h)
 f=z[h:k];old=f
 def edit(a,t):
  nonlocal f
  assert f.count(a)==1,(a,f.count(a));f=f.replace(a,t)
 if live:
  top='static int ice; static ll tested,called,opens,tests,iceWins,paid;static bool repeat0;'
  sub(' propagateWindows();',' propagateWindows();ice=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"ice %ld %ld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,tested,called,opens,tests,iceWins,paid);purse.reset();closeWindows();''')
  sub('  extension=recovery/invT;','  repeat0=false;extension=recovery/invT;')
  sub('      tide.record(s);++accepted;', '      iceWins+=repeat0;tide.record(s);++accepted;')
  sub('   tide.record(s);\n  }\n  else{', '   paid+=repeat0;tide.record(s);\n  }\n  else{')
 else:
  top=f'static constexpr int ice={m};'
 sub('   chance=frac<.42?10:11;', '   chance=ice&8?16:ice&4?(frac<.42?13:14):frac<.42?10:11;')
 sub('GAP=6;coalP=6;','GAP=6;coalP=ice&16?8:6;')
 edit(' int kept=-1;', ''' int kept=-1;
 // Retain just the best miss among the third cuts. Extra sampling bits
 // are independent of the four existing coin draws.
 int close=-1;
 unsigned gate=(b>>60);
 bool ask=(ice&3)&&gate<((ice&32)?1u:(ice&64)?8u:(ice&128)?16u:3u);
 const double allowance= .001+38*min(.01,s.invQG);
 double hurdle=-(ice&256?.38:ice&512?1.28:.80)*allowance;
 int dg0=0,dr0=0;
 double roll=0;
 TRACE'''.replace('TRACE','++tested;called+=ask;' if live else ''))
 edit('  b>>=12;', '''  if(ask&&z>hurdle-(ice&2?.75:0.)*allowance){
   if(ice&2){
    auto loss=[&](int p,int q){
     if(p==N||q==N)return 0.;
     unsigned e=junction[p][q];
     return res[p]+bid[q]-(e&524287)*scale+(e>>19)*2.e-6;
    };
    z+=min(.75*allowance,.69*max(loss(y,d),loss(o,x)));
   }
   if(z>hurdle){hurdle=z;close=w;dg0=dg;dr0=dr;roll=coin;}
  }
  b>>=12;''')
 edit(' if(kept<0)return false;', ''' if(kept<0){
  if(close<0)return false;
  kept=close;carry=roll;m.dGi=dg0;m.dEi=dr0;
  TRACE
 }'''.replace('TRACE','repeat0=true;++opens;'if live else ''))
 if live:
  edit(' return true;', ''' if(repeat0&&(ice&4096)&&!(opens&127)){
  Move h=m;deltaBlock(s,h);
  if(m.a<0||m.a>=m.b||m.b>m.c||m.c>=N||h.dC!=m.dC||h.dEi!=m.dEi||h.dGi!=m.dGi)abort();
  auto p=s.p;rotate(p.begin()+m.a,p.begin()+m.b,p.begin()+m.c+1);
  ll g,e;fullGEi(p,g,e);
  if(g!=m.dGi+s.Gi||e!=m.dEi+s.Ei||fullCost(p)!=m.dC+s.cost)abort();
  tests++;
 }
 return true;''')
 sub(old,top+'\n'+f)
 if (not live)and not(m&1 or m&2):
  # An ordinary Dunlin fan is the matched schedule control.
  z=z.replace(f,old)
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 z=adapt(dunlin())
 save('glacier',safe(z))
 for m in [20,21,22,25,85,261]:
  u=adapt(dunlin(),m);assert 'ice='in u and 'abort();' not in u
  print(m,len(u))

