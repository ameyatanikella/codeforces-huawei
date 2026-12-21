"""All final answers are scored by the same scorer. Partition the cases
by two unmodified runs of a fixed solver, before inspecting their trials."""
from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 rows=defaultdict(dict)
 full=load(tags)
 tight=set()
 for key,a in full.items():
  assert len(a['kagu_min'])==2
  if all(z[1]<=-.995 for z in a['kagu_min']):tight.add(key)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   n=r['name'];c=r['case'];s=float(r['points']);assert s>0 and int(r['cost'])<=int(r['budget']),(n,c,s)
   if not n.startswith('reservoir:'):continue
   mode=int(n.partition(':')[-1])
   l=next(v for v in (b/t/(c+'_'+n+'.log')).read_text().splitlines() if v.startswith('reservoir '))
   it,ac,count,owed,starts,forced,checks,debt,peak,fees=map(float,l.split()[1:])
   assert 0<=starts<=owed<=count and 0<ac<=it and (mode&32768==0 or checks>0)
   assert (mode&32767)>0 or count+owed+forced==0
   rows[t,c][mode&32767]=[s*25,100*math.log(it),100*math.log(ac),count,owed,starts,forced,checks,debt,peak,fees]
 modes=sorted(next(iter(rows.values())))
 assert len(rows)==len(full) and all(sorted(v)==modes for v in rows.values())
 print(len(rows),'cases',len(tight),'tight',len(modes),'choices',int(sum(v[7]for r in rows.values()for v in r.values())),'checked')
 print('mode affected  over% starts forced meanDebtBP meanRate peakDebtBP')
 for m in modes:
  a=[r[m]for r in rows.values()]
  n,w,p,f,ch,debt,peak,fee=map(sum,zip(*(u[3:]for u in a)))
  if n:print('%4d %6d %7.2f %6d %4d %8.2f %7.3f %8.2f'%(m,sum(u[4]>0 for u in a),100*w/n,p,f,1.e4*debt/max(1,w),fee/n,max(u[9]for u in a)*1.e4))
 def info(v):return '%+.4f (%.4f)'%(st.mean(v),st.stdev(v)/len(v)**.5) if len(v)>1 else '---'
 print('contrast gain SE wins losses work accepted tight other panels')
 for i,j in [(m,0)for m in modes if m]+[(32,1),(2,4),(16,8),(64,128),(512,256),(1024,1),(74,1),(148,1)]:
  if i not in modes or j not in modes:continue
  a={key:r[i][0]-r[j][0]for key,r in rows.items()}
  print('%d/%d'%(i,j),info(list(a.values())),'%d/%d'%(sum(v>1e-7 for v in a.values()),sum(v< -1e-7 for v in a.values())),
    *['%+.2f'%st.mean(r[i][u]-r[j][u]for r in rows.values())for u in (1,2)],
    *[info([v for k,v in a.items()if (k in tight)==sub])for sub in (True,False)],
    *['%+.3f'%st.mean(v for (t,c),v in a.items()if t==tag)for tag in tags])
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','redshank_min','petronia_min','sunbittern_min','reservoir:0','reservoir:1','reservoir:74','reservoir:148'])
if __name__=='__main__':analyze(sys.argv[1:])
