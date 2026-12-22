from matched import compare as show_paired
import sampleepisodes
from extensions import *
from balanced_clock import test
n='lkepisodes'
def build(mode=None,parent=None,dry=False):
 z=sampleepisodes.model(parent)
 coeff=['0.']*24 if dry else (k/'episode_coef.txt').read_text().split()
 assert len(coeff)==24
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 code=source('episodewalk').replace('HORIZON_COEFFICIENTS',','.join(coeff))
 sub('static void anneal(State&s',code+'static void anneal(State&s')
 sub('if(frac>=.12&&frac<.959)relief.update(s,frac);','if(frac>=.12&&frac<.959){relief.update(s,frac);horizon.price(s,frac);}')
 if mode is None:
  sub(' likely.init();',' horizon.mode=atoi(envs("STUDY","0"));if(horizon.mode)likely.init();')
  sub('purse.reset();closeWindows();',r'''fprintf(stderr,"episode %ld %ld %.8f %d %d %ld\n",iters,accepted,horizon.time,episodes.observations,episodes.updates,horizon.work);
 purse.reset();closeWindows();''')
 else:
  sub(' int mode=0;\n double time=0;\n long work=0;',f' static constexpr int mode={mode};')
  for s in ['    ++work;','   if(mode&65536)if(!isfinite(v)||v< -3.||v>3.)abort();','  double start=elapsed();\n  auto &obs=episodes;','  time+=elapsed()-start;']:
   sub(s,'  auto &obs=episodes;'if 'auto &obs' in s else '')
  assert not any(t in z for t in ['STUDY','abort();','FEATURE_PATH','episodeLabels','fprintf(stderr','SYNTHETIC_REFERENCE'])
 return z
def stats(tag):
 for p in sorted(next(iter(read([tag]).values()))):
  if not p.startswith(n+':'):continue
  rows=[list(map(float,a.read_text().split()[1:]))for a in (g/tag).glob('*_'+p+'.log')]
  print(p,*[round(x*y,3) for x,y in zip(map(st.mean,zip(*rows)),[1.e-6,.001,1000.,1.,1.,.001])])
def proof():
 tag='lkepisodesproof';write(n,build());cc(n)
 trial(tag,'balance35',1,[n+':'+str(65536+x)for x in [1,2,16,32,128,512,1024,8192,16384,131072,1048576]],.71,531129,include={1,2,3,4,6,7,8,9,10,11,13,14,15,16,18,20,21,22,23,25})
 stats(tag)
def launch():
 proof()
 tag='lkepisodes_a'
 modes=[0,1,2,4,8,16,18,20,32,64,128,256,512,1024,2048,4096,4098,8192,16384,32768,131072,262144,524288,1048576]
 test(tag,'balance35',0,[n+':'+str(i) for i in modes]+['judge403035776']+['pathlk'+str(v)for v in [26,34,36,46,47,48,49,50,51,52,53,54,55,56,57,58,59]if(g/('pathlk'+str(v))).exists()],3.6,971251)
 stats(tag);report([tag])
if __name__=='__main__':
 from sixpace import use_recent
 use_recent();launch()
