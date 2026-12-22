"""A paired, balanced search for causal differences between components.

For each input the 32 rows are all 16 signs and their opposites. Columns
are orthogonal to each other and to every product of two columns. Random
column permutations and sign flips vary independently by generated input.
Only development binaries read the design. A released solver is rebuilt
without the design, selectors, and instrumentation.
"""
from twelfth_bundle import *
import learning,circuitrace,inspect
import balanced_clock as clk
from sixpace import use_recent
from collections import defaultdict
n='lkorthogonal'
axes=['two_strings','shuttle','history_walk','corridor','sweep','credit','reopen',
 'high_gate','more_changes','slow_cooling','strong_relief','long_relief',
 'early_turn','strong_price','late_window','more_depth']
def build():
 z=learning.build(7,precise.narrow())
 z=corridorfill.build(2,z)
 z=circuitrace.build(1026,z)
 z=frontierstack.design(16384,z)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static int N;', '''static unsigned switches;
static bool gateOn(unsigned i){return (switches>>i)&1;}
static int N;''')
 sub('  if(depth&&two.search','  if(gateOn(0)&&depth&&two.search')
 sub('   if(soft&&!(iters&2047)){','   if(gateOn(1)&&soft&&!(iters&2047)){')
 sub(' static constexpr int mode=1026;', ' int mode=0;')
 sub('   if(soft&&frac>.12&&frac<.958&&!(iters&(impact.mode','   if(impact.mode&&soft&&frac>.12&&frac<.958&&!(iters&(impact.mode')
 sub(' static constexpr int plan=2;int stamp=0,serial=0;', ' int plan=0,stamp=0,serial=0;')
 sub(' static constexpr int mode=16384;int seen[505]', ' int mode=0,seen[505]')
 sub(' static constexpr int mode=7;', ' int mode=0;')
 sub(' scan=2;term=.6;', ''' switches=unsigned(atoi(envs("STUDY","0")));
 impact.mode=gateOn(2)?1026:0; fillGap.plan=gateOn(3)?2:0;
 activeSweep.mode=gateOn(4)?16384:0; opening.mode=gateOn(5)?7:0;
 scan=2;term=.6;''')
 # Set policy before the first read of any parameter.
 sub(' switches=unsigned(atoi(envs("STUDY","0")));','')
 sub(' RNG rng(strtoull(envs("ROUTE_RNG",',' switches=unsigned(atoi(envs("STUDY","0")));\n RNG rng(strtoull(envs("ROUTE_RNG",')
 sub('retried=false,extraSteps=8;', 'retried=false,extraSteps=gateOn(6)?8:0;')
 sub('.72*(.45+frac)','(gateOn(7)?.94:.52)*(.45+frac)')
 sub('factor=1.82,initprice=.35,pEnd=0.747;','factor=gateOn(8)?2.13:1.54,initprice=gateOn(13)?.68:.035,pEnd=0.747;')
 sub('fade=.058;', 'fade=gateOn(9)?.086:.039;')
 sub('  strength=.855;', '  strength=gateOn(10)?.985:.68;')
 sub('    if(frac>=.12&&frac<.959){','    if(frac>=.12&&frac<(gateOn(11)?.977:.85)){')
 sub(' double reflect=.385;', ' double reflect=gateOn(12)?.29:.47;')
 sub('    double u=frac/stopsoft;','    double u=frac/stopsoft;')
 sub('pressure=scale*.075*.25*control*pow(2.0/.075,u*u);','pressure=scale*.075*.25*control*pow(2.0/.075,gateOn(14)?u*u*u:u*sqrt(u));')
 sub('   layers=frac<.44?12:12;', '   layers=gateOn(15)?15:8;')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"series %u %ld %ld %.9f\n",switches,iters,accepted,scal);
 purse.reset();closeWindows();''')
 return z
def design(seed):
 rng=random.Random(seed)
 d={}
 for case in range(1,26):
  col=rng.sample(range(16,32),16);flip=rng.randrange(1<<16)
  rows=[flip^sum(((j&t).bit_count()&1)<<i for i,t in enumerate(col))for j in range(32)]
  rng.shuffle(rows)
  for p in range(16):
   assert sum((w>>p)&1 for w in rows)==16
   for q in range(p):assert sum((w>>p)&(w>>q)&1 for w in rows)==8
  assert len(set(rows))==32 and all((65535^u)in rows for u in rows)
  d[case]=rows
 return d
def experiment(tag,group,seed,sibling=0):
 d=design(seed)
 (k/(tag+'_masks.json')).write_text(json.dumps(dict(axes=axes,design=d),indent=1))
 trialtext=inspect.getsource(clk.bind).replace('def bind():','def factorial():')
 b=' ns=globals();exec(s,ns)'
 assert trialtext.count(b)==1
 trialtext=trialtext.replace(b,""" s=s.replace("STUDY=m or '0'", "STUDY=str(design_plan[r['profile']][int(m)])if e=='lkorthogonal' else m or '0'")
 ns=globals();exec(s,ns)""")
 ns=vars(clk).copy();ns['design_plan']=d
 exec(trialtext,ns)
 extra=['pathlk'+str(i)for i in [84,85,86,87,88,89]if tag=='lkortho_b' and(g/('pathlk'+str(i))).exists()]
 ns['factorial']()(tag,group,sibling,[n+':'+str(i)for i in range(32)]+['judge403035776','pathlk47','pathlk65','pathlk78','pathlk64']+extra,3.6,seed)
 report([tag])
def raw(tag):
 masks=json.loads((k/(tag+'_masks.json')).read_text())
 assert masks['axes']==axes
 table=defaultdict(dict)
 group=json.loads((g/tag/'info.json').read_text())['group']
 rows={r['id']:r for r in json.loads((g/group/'manifest.json').read_text())['cases']}
 for r in csv.DictReader((f/(tag+'.csv')).open()):
  if not r['tag'].startswith(n+':'):continue
  case=r['id']
  file=g/tag/(case+'_'+r['tag']+'.log')
  label,number,tried,accepted,scale=file.read_text().split()
  assert label=='series'and int(number)==masks['design'][str(rows[case]['profile'])][int(r['tag'].split(':')[1])]
  table[case][int(number)]=(25*float(r['points']),math.log(int(tried)),math.log(max(1,int(accepted))))
 return {rows[id]['family']:v for id,v in table.items()if len(v)==32}
def measures(inputs):
 out=[]
 for i,a in enumerate(axes):
  def diff(row,c):return sum(x[c]*(1 if mask>>i&1 else -1)for mask,x in row.items())/16
  score,steps,accepted=[[diff(row,q)for row in inputs.values()]for q in range(3)]
  mean=st.mean(score);se=st.stdev(score)/len(score)**.5
  out.append([a,len(score),mean,se,sum(t>0 for t in score),st.mean(steps),st.mean(accepted)])
 return out
def report(tags):
 d={}
 for tag in tags:d.update(raw(tag))
 if len(d)<2:return
 out=measures(d)
 print('axis n score SE signs log-steps log-accepted')
 for a,m,v,e,p,c,r in sorted(out,key=lambda x:-abs(x[2])):
  print('%14s %d %+.4f %.4f %2d %+.3f %+.3f'%(a,m,v,e,p,c,r))
 return out
if __name__=='__main__':
 from sequential import run
 if len(sys.argv)>1:report(sys.argv[1:])
 else:
  use_recent();write(n,build());cc(n)
  experiment('lkortho_a','balance60',5097513)
  run('afterortho')
