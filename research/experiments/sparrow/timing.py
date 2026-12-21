import sys,os,csv,shlex
from pathlib import Path
d=Path(__file__).parent
def commands(i):
 for line in (d/('b'+i+'.sh')).read_text().splitlines():
  if i=='79' and line.startswith('others='):
   names=[prefix+r.split()[1]for r in (d/'runs.tsv').read_text().splitlines()[63:90]for prefix in ('equal_','observe_')]
   line='others="'+' '.join(names)+'"'
  if i=='81' and line.startswith('tests='):
   line='tests="'+' '.join('conifer:'+str(k)for k in range(33))+'"'
  if i in ('61','78') and line.startswith('bash "$D"/') and '_probe.sh 'in line:
   path=line.split('/')[1].split()[0]
   fields={}
   for task in (d/path).read_text().splitlines():
    if task.startswith(('base=','arms=')):fields[task.split('=')[0]]=task.split("'",2)[1]
    if 'bench.py 'in task:
     for key,val in fields.items():task=task.replace('$'+key,val)
     yield task
  yield line
for i in sys.argv[1:]:
 t=0;pending=0;done=0;env={}
 for line in commands(i):
  if i=='56':
   line=line.replace("$(printf 'ginkgo:%s ' {0..48})",' '.join('ginkgo:'+str(k) for k in range(49)))
  if i=='59' and line.startswith('names='):
   line='names="'+' '.join('equal_'+r.split()[1]for r in (d/'runs.tsv').read_text().splitlines()[:63])+'"'
  for name,val in env.items():line=line.replace('$'+name,val)
  words=shlex.split(line)
  if len(words)==1 and '='in line:
   a,b=words[0].split('=',1);env[a]=b
  if 'probe.py 'in line and 'REF='in line:
   j=next(j for j,w in enumerate(words) if w.endswith('probe.py'))
   tag,exe,tl,*arms=words[j+1:]
   ref=next(w.split('=')[1]for w in words if w.startswith('REF='))
   path=d/(ref+'.csv')
   if not path.exists():continue
   panel=next((set(k.zfill(2) for k in w[6:].split(','))for w in words if w.startswith('PANEL=')),None)
   cases=set(r['case']for r in csv.DictReader(path.open()) if panel is None or r['case'][1:3] in panel)
   total=len(cases)*len(arms)
   output=d/(tag+'.csv')
   already=max(0,len(list(csv.reader(output.open())))-1)if output.exists() else 0
   done+=already;pending+=max(0,total-already)
   t+=max(0,total-already)*(float(tl)+.066)/7
   continue
  if 'bench.py 'not in line:continue
  j=next(j for j,w in enumerate(words)if w.endswith('bench.py'))
  tag,folder,ks,tl,*arms=words[j+1:]
  n=len(ks)*next((len(w.split(','))for w in words if w.startswith('PANEL=')),25)
  path=d/(tag+'.csv')
  finished=0 if not path.exists()else max(0,len(list(csv.reader(path.open())))-1)
  done+=finished;pending+=max(0,n*len(arms)-finished)
  t+=sum(float(arm.split('@')[1]if '@' in arm else tl)+.016 for arm in arms)/7*max(0,n-finished/len(arms))
 print(i,done,'done',pending,'left','%.1f wall min plus builds, checks and analysis'%(t/60))
