from matched import compare as show_paired
from extensions import *
from balanced_clock import test
n='lktrade'
def build(mode=None,parent=None):
 z=parent or extend(4)
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',source('tilt')+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng', ''' RNG axis(rng.s^0xb32cf9721ULL);
 static Pivot dual;RNG pivotRng''')
 sub('if(frac>=.12&&frac<.959)relief.update(s,frac);\n    else relief.strength=0.;', '''if(frac>=.12&&frac<.959){
     relief.update(s,frac);
     trade.set(s,frac,axis);
    }else relief.strength=trade.money=trade.risk=0.;''')
 sub('if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);', 'if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd)+trade.money;')
 if mode is not None:
  sub(' int plan=0;\n double money=0,risk=0;',f' static constexpr int plan={mode};\n double money=0,risk=0;')
  sub(' int calls=0;\n double billScale=0,riskScale=0;')
  sub('++calls;billScale+=abs(money);riskScale+=abs(risk);')
  assert not any(k in z for k in ('STUDY','abort();','fprintf(stderr'))
 else:
  sub(' RNG axis(rng.s^0xb32cf9721ULL);',' trade.plan=atoi(envs("STUDY","0"));RNG axis(rng.s^0xb32cf9721ULL);')
  sub('purse.reset();closeWindows();',r'''fprintf(stderr,"trade %ld %ld %d %.7f %.7f\n",iters,accepted,trade.calls,trade.billScale,trade.riskScale);
 purse.reset();closeWindows();''')
 return z
def pilot():
 tag='lktrade_a'
 write(n,build());cc(n)
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,9,17,33,34,40,48,66,80,258,260,264,272,520,1032]
 test(tag,'balance32',0,[n+':'+str(i)for i in modes]+['judge403035776']+['pathlk'+str(v)for v in [26,34,36,40,44,46,47,48,49,50,51,52,53,54,55,56,57,58,59]if(g/('pathlk'+str(v))).exists()],3.6,749103)
 report([tag])
if __name__=='__main__':
 from sixpace import use_recent
 use_recent()
 pilot()
