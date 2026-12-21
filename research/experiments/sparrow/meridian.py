"""Commit the directions consistent over the four randomized panels,
then test the combined move and omissions on four unseen families.
No individual official-case result is used."""
from summit import *
import statistics as st
from pathlib import Path
def shared():
 rows=list(csv.DictReader((d/'hemlock100.csv').open()))
 assert len(rows)==1600
 kept={}
 for name in factorNames:
  a={g:[]for g in ['hemlockW','hemlockA','hemlockS','hemlockB']}
  for r in rows:
   if r['factor']==name:a[r['panel']].append(float(r['points']))
  assert all(len(v)==25 for v in a.values())
  x=[st.mean(v)for v in a.values()]
  if (min(x)>0 or max(x)<0)and abs(st.mean(x))>=.05:kept[name]=min(x)>0
 return kept
axes=shared()
def global_choice(z,half=False):
 return design(z,{k:middle[k][int(v)]if half else 'high'if v else 'low'for k,v in axes.items()})
def palmchat():return global_choice(kagu(),True)
def gallinule():return global_choice(kagu())
def sapsucker():return align(global_choice(kagu()),62)
def instrument():
 # Use fixed axes but allow one omission, the full step or a return to
 # the original implementation. Factor decisions are inside phase updates.
 prototype=design(kagu(),{})
 delta={}
 for i,(k,w) in enumerate(axes.items()):
  a=design(kagu(),{k:'high' if w else 'low'})
  dif=[(m,t)for m,t in zip(prototype.splitlines(),a.splitlines())if m!=t]
  assert len(dif)==(2 if k=='archive_time'else 1) and len(prototype.splitlines())==len(a.splitlines()),(k,dif)
  if k=='archive_time':assert tuple(v.replace('oldP','oldFan')for v in dif[0])==dif[1]
  m,t=dif[0]
  assert '=' in m
  delta[k]=m,t
 # Switches are inserted using the design form. Not by splitting
 # expressions, as several changes are in the same C++ declaration.
 z=design(kagu(),{k:f'pc{k}'for k in axes})
 for i,(k,w)in enumerate(axes.items(),1):
  a=design(kagu(),{k:'pcHERE'})
  m,t=delta[k]
  changed=next(x for x in a.splitlines()if 'pcHERE' in x)
  left,right=changed.split('pcHERE')
  def part(s):
   assert s.startswith(left)and s.endswith(right)
   return s[len(left):len(s)-len(right)if right else len(s)]
  repl=f'((lineDrop!={i}&&lineDrop!=99)?({part(t)}):({part(m)}))'
  assert 'pc'+k in z
  z=z.replace('pc'+k,repl)
 assert 'pcHERE'not in z
 z=z.replace('static int N;', 'static int lineDrop;\nstatic int N;')
 z=z.replace(' propagateWindows();',' propagateWindows();lineDrop=atoi(envs("MODE","0"));')
 z=z.replace('purse.reset();closeWindows();','fprintf(stderr,"meridian %ld %ld\\n",iters,accepted);purse.reset();closeWindows();')
 assert z.count('{')==z.count('}')and 'hemlock'not in z
 return z
from smallband import medium_gate
if __name__=='__main__':
 print(axes)
 if not sys.argv[1:]:
  z=instrument()
  print('meridian',len(z),flush=True)
  p=b/'meridian.cpp'
  if p.exists():assert p.read_text()==z
  elif 'inspect'not in os.environ:p.open('x').write(z)
 for name in sys.argv[1:]:
  z=medium_gate(globals()[name]())
  assert z.count('{')==z.count('}') and 'lineDrop'not in z and 'envs("MODE"'not in z and 'tlMode'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
