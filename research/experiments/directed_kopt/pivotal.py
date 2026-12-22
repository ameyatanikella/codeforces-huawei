from matched import compare as show_paired
import marginaldata
from marchrelease import deepMove
from extensions import *
from balanced_clock import test
n='lkpivotal'
def build(mode=None,parent=None,dry=False):
 z=parent or deepMove(32)
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 def weights(t):
  a=(k/(t+'regret_coef.txt')).read_text().split()if not dry else ['0.']*24
  assert len(a)==24
  return ','.join(a)
 block=source('pivotal').replace('FIRST_PASS',weights('raw')).replace('SECOND_PASS',weights('log'))
 sub('static void makeCandidates(){',marginaldata.code()+block+'static void makeCandidates(){')
 sub('toll=.15;slotPrices();edgePrices(1.0/QG_EST);','toll=.15;slotPrices();edgePrices(1.0/QG_EST);pivotal.init();')
 sub('if(frac>=.12&&frac<.959)relief.update(s,frac);','if(frac>=.12&&frac<.959){relief.update(s,frac);pivotal.adjust(frac,scal,relief.rebate);}')
 sub('value=(1.-blend)*value*(r*4.9)+blend*fresh-drop*(i+1==j);', '''value=(1.-blend)*value*(r*4.9)+blend*fresh-drop*(i+1==j);
  if(pivotal.mode&2)value+=1.8*pivotal.value(u,v);''')
 sub('-.002*((e>>19)*.001)-res[x]-bid[y];','-.002*((e>>19)*.001)-res[x]-bid[y]+(pivotal.mode&4?.19*scal*pivotal.value(x,y):0.);')
 sub('return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);','return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001)-(pivotal.mode&4?.19*scal*pivotal.value(x,y):0.);')
 if mode is None:
  sub('pivotal.init();','pivotal.mode=atoi(envs("STUDY","0"));pivotal.init();')
  sub('purse.reset();closeWindows();',r'''fprintf(stderr,"pivot %ld %ld %ld %.7f\n",iters,accepted,pivotal.visits,pivotal.spent);
 purse.reset();closeWindows();''')
 else:
  sub(' int mode=0;\n float chance[505][505];',f' static constexpr int mode={mode};\n float chance[505][505];')
  for t in [' double spent=0;\n long visits=0;', '  double before=elapsed();\n  static Calendar cal;', '    ++visits;', '  spent=elapsed()-before;']:
   sub(t,'  static Calendar cal;' if 'Calendar'in t else '')
  assert all(w not in z for w in ['STUDY','abort();','fprintf(stderr'])
 return z
def stats(tag):
 for m in sorted(next(iter(read([tag]).values()))):
  if not m.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+m+'.log')]
  a,b,c,d=list(map(st.mean,zip(*rows)))
  print(m,'steps %.2fM accepted %.1fk features %.1fk duration %.1fms'%(a/1.e6,b/1000,c/1000,d*1000))
def proof():
 write(n,build());cc(n);tag='lkpivotalproof'
 trial(tag,'balance40',1,[n+':'+str(x)for x in [1,2,4,8,17,21,129,257,4097,8193]],1.02,428271,include={1,2,3,5,6,7,8,9,10,12,13,14,15,17,18,19,22,23,25})
 stats(tag)
def pilot():
 assert len(read(['lkpivotalproof']))==19
 tag='lkpivotal_a'
 modes=[0,1,2,4,5,9,13,17,20,21,25,33,65,129,257,273,513,529,1025,2049,4097,4113,8193]
 test(tag,'balance40',0,[n+':'+str(i)for i in modes]+['judge403035776']+['pathlk'+str(v)for v in [26,36,47,49,51,52,53,54,55,56,57,58,59]if(g/('pathlk'+str(v))).exists()],3.6,922466)
 stats(tag);report([tag])
if __name__=='__main__':
 from sixpace import use_recent
 use_recent()
 if not (f/'lkpivotalproof.csv').exists():proof()
 pilot()
