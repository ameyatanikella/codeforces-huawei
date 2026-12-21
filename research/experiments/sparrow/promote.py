"""Include two copies of the incumbent in each still-unstarted screen.
Do not touch the manifests of completed or in-progress experiments."""
from leader import *
import sys,re
def promote(tag):
 label=control()
 p=d/('b'+tag+'.sh')
 lines=p.read_text().splitlines()
 for q in lines:
  if 'bench.py ' in q or 'probe.py ' in q:
   dest=q.split('bench.py ' if 'bench.py ' in q else 'probe.py ')[1].split()[0]
   if (d/(dest+'.csv')).exists():raise ValueError((tag,dest,'already started'))
 out=[]
 for line in lines:
  if 'spinnaker spinnaker:r v36d v38_original v38_original:r' in line:
   head,mid,tail=line.partition('spinnaker spinnaker:r v36d v38_original v38_original:r')
   # Preserve an earlier high-scoring control once and drop any of
   # its repeats. Refresh the primary pair in place, idempotently.
   old=[]
   while True:
    t=re.search(r'([a-z0-9_]+_min) \1:r $',head)
    if not t:break
    if t[1]!=label and t[1]not in old:old.append(t[1])
    head=head[:t.start()]
   body=tail.rstrip('"\'')
   suffix=tail[len(body):]
   parts=[q for q in body.split() if q not in (label,label+':r')]
   for x in old:
    if x not in parts:parts.append(x)
   line=head+label+' '+label+':r '+mid+' '+' '.join(parts)+suffix
   if '@14' in line and label+'@14' not in line:line+=' '+label+'@14'
  if 'bench.py ' in line and '@14' in line and label+'@14' not in line:
   line+=' '+label+'@14'
  if (line.startswith('v=') or line.startswith('arms=')) and '$base ' in line:
   line=re.sub(' '+re.escape(label)+r'(:r)?(?=[ "\x27])','',line)
  out.append(line)
 if tag=='27r':
  present=next(row for row in out if row.startswith("base="))
  needed="ibis_min:r vireo_min:r ruff_min:r falcon_min:r auk_min:r".split()
  more=" ".join(x for x in needed if x not in present)
  out=[('cross="$base '+more+'"') if row.startswith('cross=')else row for row in out]
 p.write_text('\n'.join(out)+'\n')
if __name__=='__main__':
 for v in sys.argv[1:]:promote(v)
