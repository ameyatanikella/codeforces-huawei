from pathlib import Path
import zipfile,re,hashlib
v=Path('versions/compact');p=Path('research/results/analyses/quarry.md')
for link in re.findall(r'\]\((.*?)\)',p.read_text()):
 assert (p.parent/link).exists(),link
print('Report links verified.')
for arc,ending in [('v36c_candidates',''),('v36c_450','_450')]:
 with zipfile.ZipFile(v/(arc+'.zip')) as z:
  assert z.testzip()==None
  assert len(z.namelist())==3
  for n in ['quarry','strata36','contrast36']:
   file=n+ending+'.cpp'
   b=z.read(file)
   assert b==(v/file).read_bytes()
   base=(v/(n+'.cpp')).read_bytes()
   assert b==(base.replace(b'"4.75"',b'"4.50"') if ending else base)
   size=len(b)+b.count(b'\n')-b.count(b'\r\n')
   assert size<=65536
   print(file,size,hashlib.sha256(b).hexdigest())
