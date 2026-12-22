from seastate import *
from workshop import trial,os
cohort='harrier ruff loon falcon sanderling seriema spoonbill budgerigar eider jacana gallinule tody bluejay koel longspur'.split()
panel=[('seaTest0','seaway',0),('swellTest0','swell',0),('seaTest1','seaway',1)]
def key0(n):return 'foresp'if n=='spinnaker'else n+'_min'
def observe(f):
 t,name,h=f
 metadata={q['id']:q for q in json.load(open(b/name/'manifest.json'))['cases']if q['sibling']==h}
 v=read([t]);assert len(v)==len(metadata)==25
 for (_,c),r in v.items():
  assert metadata[c]['sha']==hashlib.sha256((b/name/(c+'.in')).read_bytes()).hexdigest()
  assert int(r['dunlin_min']['budget'])==int(metadata[c]['budget'])
 return v
def stats(group):
 xx=matrix();Q=['spinnaker']+cohort
 true={n:xx[n+'_g23'] for n in Q}
 readings=[observe(f)for f in group]
 s={n:[] for n in Q}
 for r in readings:
  for n in Q:s[n]+=list(float(g[key0(n)]['points'])for _,g in sorted(r.items()))
 N=len(readings);print('Cases',len(s[Q[0]]),' '.join(t for t,n,h in group))
 for tit,subset in [('all',Q),('core',cohort),('near',cohort[4:])]:
  if N==1:
   for what,a in [('judge',true),('new',s)]:
    p,ix=profile(a,subset)
    print(tit,what,'top2 %.4f independent %.3f median %.4f leading %.4f %.4f'%(p['top2'],p['independent'],p['median'],p['sd1'],p['sd2']))
  pred=[sum(s[n])/N for n in subset];target=[sum(true[n])for n in subset]
  m=rank_metrics(pred,target)
  print(tit,'ordering %.3f r %.3f actual improvement using top quarter %.3f'%(m['pairs'],m['r'],m['top25_gain']))
 for ref in ('dunlin_min','kagu_min'):
  mean=lambda a:sum(float(g[a]['points']) for r in readings for g in r.values())/N
  v=.5*(mean(ref)+mean(ref+':r'))
  print(ref,*(n+'%+.3f'%(mean(key0(n))-v)for n in Q))
def run(f):
 t,name,h=f
 names=[key0(k)for k in ['spinnaker']+cohort]
 for n,k in zip(names,['spinnaker']+cohort):
  assert Path('versions/compact',k+'.cpp').read_bytes()==(b/(n+'.cpp')).read_bytes()
  assert (b/n).stat().st_mtime>=(b/(n+'.cpp')).stat().st_mtime
 trial(t,name,h,names,3.39,12345-87123*h)
 stats([f])
if __name__=='__main__':
 for f in panel:run(f)
 stats([panel[0],panel[2]])
