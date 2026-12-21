"""Re-run incomplete panel groups, then combine only whole sets of matched scores."""
import panel as p
import sys,os,csv,random
def resume(src,target):
 settings=(p.B/src/'settings.txt').read_text().splitlines()[1].split()
 old,g,tl,seed,*allarms=settings
 assert old==src and allarms[-5:]==p.BASE
 cases=p.cases(g);rows=p.read(src)
 complete={c:w for c,w in rows.items()if set(w)==set(allarms)}
 paths={q.parent.name+'/'+q.stem:q for q in cases}
 missing=[q for k,q in paths.items()if k not in complete]
 assert len(missing)+len(complete)==len(cases)
 print('Complete',len(complete),'remaining',len(missing),flush=True)
 rest=target+'rest'
 if missing:
  p.cases=lambda group:list(missing)
  if not (p.D/(rest+'.csv')).exists():p.run(rest,g,tl,seed,*allarms[:-5])
  r=p.read(rest)
  assert all(set(u)==set(allarms)for u in r.values()) and not(set(complete)&set(r))
  complete.update(r)
 assert set(complete)==set(paths)
 with (p.D/(target+'.csv')).open('x')as out:
  cols=list(next(iter(next(iter(complete.values())).values())))
  w=csv.DictWriter(out,fieldnames=cols);w.writeheader()
  for d in complete.values():
   for data in d.values():w.writerow(data)
 p.report(target,extra=True)
if __name__=='__main__':resume(*sys.argv[1:])
