"""Test the four largest paired effects in independent releases."""
from hemlock import *
from talus import align
import csv,statistics as st,json
middle={
 'quick_archive':('2','4'),'fan_archive':('2','4'),
 'fan_rate':('(frac<.42?8:9)','(frac<.42?12:13)'),
 'active':('2','6'),'coal':('5','7'),
 'rescue':('.61','.83'),'ramp':('.70','1.30'),
 'movement':('1.64','2.0'),'fade':('.047','.0715'),
 'allowance':('.41','.59'),'credit':('.74','.90'),
 'extension':('1.37','1.89'),'depth':('10','14'),
 'relief':('.800','.910'),'archive_time':('.36','.54'),'cuts':('26','34')}
assert list(middle)==factorNames
def pick():
 data=list(csv.DictReader((d/'hemlock50.csv').open()))
 assert len(data)==800 and {r['panel']for r in data}=={'hemlockW','hemlockA'}
 groups=[]
 for i,n in enumerate(factorNames):
  a=[float(r['points'])for r in data if r['factor']==n]
  assert len(a)==50 and st.stdev(a)>0
  groups.append((abs(st.mean(a))/(st.stdev(a)/len(a)**.5),i,st.mean(a)>0))
 result={factorNames[i]:up for _,i,up in sorted(groups,reverse=True)[:4]}
 dest=d/'summit_choices.json'
 if dest.exists():assert result==json.loads(dest.read_text())
 else:dest.open('x').write(json.dumps(result)+'\n')
 return result
def make(name,opts):
 back={n:middle[n][int(up)]if name=='sunbird'else 'high'if up else 'low'for n,up in opts.items()}
 z=design(kagu(),back)
 if name=='kinglet':z=align(z,62)
 assert 'hemlock.select' not in z and 'getenv("MODE")'not in z and 'tlMode'not in z
 return z
from smallband import medium_gate
if __name__=='__main__':
 opts=pick()if 'inspect'not in os.environ else dict(quick_archive=True,rescue=False,relief=True,movement=False)
 for name in sys.argv[1:]:
  z=medium_gate(make(name,opts));assert z.count('{')==z.count('}')
  print(name,len(z),opts,flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
