"""Independent siblings, conditioned on broad control response in local
pilots. No access to individual judge labels, seeds, or the new responses."""
from duels import *
import sys,random
from coast import generate
name='foreshore';seed=96812377
def design():
 rng=random.Random(seed)
 options=defaultdict(list)
 groups=[('scree',['timeCoast']),('headland',['yokeCoast']),('bayfield',['cfScale'+str(i)for i in range(5)])]
 check=set()
 for origin,tags in groups:
  info=json.load(open(d/(origin+'.json')))['profiles']
  cases={u['id']:u for u in json.load(open(b/origin/'manifest.json'))['cases']}
  for (_,p),r in read(tags).items():
   a=[float(r[k]['points'])for k in ('dunlin_min','dunlin_min:r','kagu_min','kagu_min:r')]
   m=st.mean(a);s=st.stdev(a)
   spec=info[int(p[1:3])-1]
   assert cases[p]['family']==spec['family'] and cases[p]['budget']==int(r['dunlin_min']['budget'])
   assert spec['family']not in check;check.add(spec['family'])
   options[sum(m>=q for q in [30,35,40,45]),sum(s>=q for q in [.009,.027])].append(spec)
 assert len(check)==75
 # Match broad marginals and ensure diversity in each range.
 pattern=[[2,3,1],[1,3,1],[1,3,2],[1,2,1],[0,2,2]]
 selected=[]
 for i,row in enumerate(pattern):
  for j,h in enumerate(row):selected+=rng.sample(sorted(options[i,j],key=lambda a:a['family']),h)
 rng.shuffle(selected)
 assert len(selected)==25 and len(set(q['family']for q in selected))==25
 cfg=dict(format=1,engine='physical',profiles=[dict(v,profile=i+1)for i,v in enumerate(selected)])
 dest=d/(name+'.json')
 if dest.exists():assert json.load(open(dest))==cfg
 else:
  with dest.open('x')as out:json.dump(cfg,out,indent=2)
 return cfg
def build():
 generate(design(),seed,5,str(b/name),6)
 rows=json.load(open(b/name/'manifest.json'))['cases']
 assert len({v['seed']for v in rows})==len({v['sha']for v in rows})==125
 assert all(len(set(q['n']for q in rows if q['profile']==i))==1 for i in range(1,26))
def run(tag,h,arms):
 from workshop import trial
 # The sibling changes the instance only, each solution retains its
 # original default random stream at every stage of the study.
 trial(tag+str(h),name,h,arms,3.39,12345-h*87123)
def audit(tags):
 meta={r['id']:r for r in json.load(open(b/name/'manifest.json'))['cases']}
 R=read(tags);sets={};families=defaultdict(set)
 assert len(R)==25*len(tags)
 for (t,p),g in R.items():
  u=meta[p];key=(t,p);fam=u['family']
  assert u['sibling']==int(t[-1])and u['budget']==int(g['dunlin_min']['budget'])
  assert hashlib.sha256((b/name/(p+'.in')).read_bytes()).hexdigest()==u['sha']
  assert fam not in families[t];families[t].add(fam);sets[key]=fam
 assert len(set(map(frozenset,families.values())))==1
 return R,sets
def evaluate(tags,arms):
 R,fams=audit(tags)
 for n in arms:
  for k in ['dunlin_min','kagu_min','v38_original']:
   print(n,k,compact(matchup(R,n,k,fams)),flush=True)
if __name__=='__main__':
 if 'build'in sys.argv:build()
 else:print(len(design()['profiles']),'families locked')
