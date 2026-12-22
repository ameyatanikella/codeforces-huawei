"""Read each released solver as a template. Insert the exact same observation
calls into a separate copy for local execution. No original is overwritten."""
from pathlib import Path
import csv,sys,subprocess,os
b=Path('bin/sparrow');d=Path(__file__).parent
def tagged(k):
 z=Path('research/sources/former_names/solver_'+k+'.cpp').read_text()
 operations=[]
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(k,a,z.count(a));z=z.replace(a,t);operations.append((a,t))
 sub('static void anneal(',(d/'progress.inc').read_text()+'\nstatic void anneal(')
 sub(' for(;;iters++){',' labProgress.begin(start);\n for(;;iters++){')
 take='    labProgress.take(s,iters,accepted,changes,win.total,1./(invT*scale),frac);\n'
 sub('double goal=N*(1-exp(',take+'    double goal=N*(1-exp(')
 sub('cur=BEST.p.empty()?cur:BEST;','labProgress.end();cur=BEST.p.empty()?cur:BEST;')
 sub('const vector<int>&out=','labProgress.show();\n const vector<int>&out=')
 x=z
 for a,t in reversed(operations):x=x.replace(t,a)
 assert x==Path('research/sources/former_names/solver_'+k+'.cpp').read_text()
 return z
def sources(n):
 return [l.split()[1]for l in (d/'runs.tsv').read_text().splitlines()][:n]
def build(n,extra):
 labels=sources(n)
 for k in extra:
  if k not in labels:labels.append(k)
 group=[]
 for k in labels:
  z=tagged(k)
  nm='observe_'+k
  file=b/(nm+'.cpp')
  if not(file.exists() and file.read_text()==z and file.with_suffix('').is_file()and file.with_suffix('').stat().st_mtime>file.stat().st_mtime):
   group.append(nm)
   if not os.getenv('inspect'):file.write_text(z)
 print('observe',len(labels),'versions',len(group),'to compile',flush=True)
 if os.getenv('inspect'):return
 for i in range(0,len(group),7):
  subprocess.run(['bash',str(d/'compile.sh'),*group[i:i+7]],check=True)
  print('completed',min(i+7,len(group)),len(group),flush=True)
 (b/'observe_arms.txt').write_text(' '.join('observe_'+k for k in labels)+'\n')
if __name__=='__main__':build(int(sys.argv[1]),sys.argv[2:])
