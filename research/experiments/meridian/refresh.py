"""When the OS delays solver calls, repeat every arm on the affected case plus its two neighbors. Preserve originals."""
from panel import *
import re
def fix(tag,delay=.28):
 original=read(tag);cases=list(original)
 arms=set()
 missed=set()
 for i,(k,t) in enumerate(original.items()):
  arms.update(t)
  if any(float(q['sec'])>float(q['tl'])+delay for q in t.values()):missed.update(range(max(0,i-1),min(len(cases),i+2)))
 assert all(len(v)==len(arms) for v in original.values())
 if not missed:
  print('no overruns',tag);return
 rows=[cases[i]for i in sorted(missed)]
 print('rerunning',tag,*rows,flush=True)
 def casearg(z):
  a,j,k=re.match(r'(.+)/p(\d+)_s(\d+)_',z).groups();j=int(j)
  return f'{a}:{int(k)}:{j-1}:{j}'
 settings=original[cases[0]]['kagu']
 repeats=tag+'retry'
 if not (D/(repeats+'.csv')).exists():run(repeats,','.join(map(casearg,rows)),settings['tl'],settings['seed'],*sorted(arms-set(BASE)))
 new=read(repeats)
 assert set(new)==set(rows) and all(set(new[v])==arms for v in new)
 out=tag+'ok'
 original.update(new)
 with (D/(out+'.csv')).open('x') as f:
  w=csv.DictWriter(f,fieldnames=list(settings))
  w.writeheader()
  for item in original.values():w.writerows(item.values())
 report(out,extra=True)
if __name__=='__main__':fix(sys.argv[1])
