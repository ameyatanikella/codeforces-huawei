from pathlib import Path
import zipfile
v=Path('versions/compact')
names=['contrast36','quarry','strata36']
for n in names:
 b=(v/(n+'.cpp')).read_bytes()
 assert b.count(b'"4.75"')==1
 b=b.replace(b'"4.75"',b'"4.50"')
 assert len(b)+b.count(b'\n')<=65536
 (v/(n+'_450.cpp')).write_bytes(b)
with zipfile.ZipFile(v/'v36c_450.zip','w',zipfile.ZIP_DEFLATED) as z:
 for n in names:
  f=v/(n+'_450.cpp')
  z.write(f,arcname=f.name)
with zipfile.ZipFile(v/'v36c_450.zip') as z:
 for n in z.namelist():
  assert z.read(n)==(v/n).read_bytes()
