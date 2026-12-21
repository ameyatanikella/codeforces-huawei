from screen import *
def run(fn):
 d=collections.defaultdict(dict)
 for x in csv.DictReader(open(fn)):
  assert x['valid']=='1'and not x['log']
  d[x['family'],x['file']][x['arm']]=x
 for y in sorted(set.intersection(*(set(a)for a in d.values()))-{'v20','v27b'}):
  for h in ('profile','unplanted','controlled','all'):
   z=collections.defaultdict(list);contrib=[]
   for (a,k),g in d.items():
    tag='profile' if a.startswith('proxy') or a.startswith('bench') else 'unplanted' if a in ('mix','block','tight','risk','ind') else 'controlled'
    if h!='all' and h!=tag:continue
    u,v=g['v27b'],g[y]
    p,q=float(u['points']),float(v['points']);t=q-p;w=t/math.log1p(t/p) if t else p
    assert v['B']==u['B']
    e=.002*(float(u['E'])-float(v['E']))*w;c=(int(u['cost'])-int(v['cost']))/float(u['B'])*w
    contrib.append([t-c-e,c,e,t])
    z[k.split('_')[1] if tag=='profile' else (a,k)].append(t)
   if not contrib:continue
   n=len(contrib);G=len(z)
   vals=[st.mean(x)*25 for x in zip(*contrib)]
   se=25/n*math.sqrt(G/(G-1)*sum((sum(x)-len(x)*vals[-1]/25)**2 for x in z.values()))
   print(y,h,n,*[round(x,5)for x in vals],round(se,5),sum(t[-1]>0 for t in contrib),sum(t[-1]<0 for t in contrib))
for fn in sys.argv[1:]:run(fn)
