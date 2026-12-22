from matched import compare as show_paired
from extensions import *
from balanced_clock import test
def build(mode=None,parent=None,check=False):
 z=parent or extend(4)
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 coef=['0.']*24 if check else (k/'better_coef.txt').read_text().split()
 assert len(coef)==24
 code=source('calendar')+source('likelihood').replace('COEFFICIENTS',','.join(coef))
 sub('static void makeCandidates(){',code+'static void makeCandidates(){')
 sub('toll=.15;slotPrices();edgePrices(1.0/QG_EST);','toll=.15;slotPrices();edgePrices(1.0/QG_EST);\n likely.init();')
 sub('if(frac>=.12&&frac<.959)relief.update(s,frac);','if(frac>=.12&&frac<.959){relief.update(s,frac);likely.bias(frac,scal,relief.rebate);}')
 sub('value=(1.-blend)*value*(r*4.9)+blend*fresh-drop*(i+1==j);', '''value=(1.-blend)*value*(r*4.9)+blend*fresh-drop*(i+1==j);
  if(likely.mode&2)value+=1.8*likely.value(u,v);''')
 sub('static double weightR,limitR,pruneR,scal;', 'static double weightR,limitR,pruneR;')
 sub('static void prepareIncoming(){', 'static double scal;\nstatic void prepareIncoming(){')
 sub('double x=weight[u][v]-alpha*res[u];', 'double x=weight[u][v]-alpha*res[u]+(likely.mode&2?.26*scal*likely.value(u,v):0.);')
 sub('-.002*((e>>19)*.001)-res[x]-bid[y];','-.002*((e>>19)*.001)-res[x]-bid[y]+(likely.mode&4?.19*scal*likely.value(x,y):0.);')
 sub('return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);','return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001)-(likely.mode&4?.19*scal*likely.value(x,y):0.);')
 if mode is not None:
  sub(' int mode=0;\n float chance[505][505]={};',f' static constexpr int mode={mode};\n float chance[505][505]={{}};')
  sub(' double peak=0;\n void init(){\n  if(!mode||N<50)return;\n  double t=elapsed();',' void init(){\n  if(N<50)return;')
  sub('  peak=elapsed()-t;')
  assert not any(t in z for t in ('abort();','STUDY','fprintf(stderr','FEATURE_PATH'))
 else:
  sub(' likely.init();',' likely.mode=atoi(envs("STUDY","0"));likely.init();')
  sub('purse.reset();closeWindows();',r'''fprintf(stderr,"likelihood %.7f %ld %ld\n",likely.peak,iters,accepted);
 purse.reset();closeWindows();''')
 return z
n='lklikely'
def pilot():
 if not(k/'better_coef.txt').exists():raise ValueError('missing model')
 write(n,build());cc(n)
 tag='lklikely_a'
 modes=[0,1,2,3,4,5,7,9,10,17,23,33,34,65,67,129,133,257,258,513,1025,2049,4097]
 test(tag,'balance31',0,[n+':'+str(m)for m in modes]+['judge403035776']+['pathlk'+str(v)for v in [26,34,36,40,44,46,47,48,49,50,51,52,53]if(g/('pathlk'+str(v))).exists()],3.6,825777)
 for i in modes:
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  print(i,*[round(a*b,3)for a,b in zip(map(st.mean,zip(*rows)),[1e3,1.e-6,.001])])
 report([tag])
if __name__=='__main__':
 from sixpace import use_recent
 from sequential import run
 run('probe_episodes second_bundle')
 use_recent()
 pilot()
