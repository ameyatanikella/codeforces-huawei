#!/usr/bin/env python3
"""packit.py SRC NAME : minify a readable solver into versions/compact/NAME.cpp"""
import sys,os,shutil,subprocess as sp
from pathlib import Path
os.chdir('/Users/ameya/Downloads/files');sys.path.insert(0,'research/experiments/sparrow')
from light import squeeze,b
d=Path('research/experiments/915_throughput');src,name=sys.argv[1:3]
s=(d/src).read_text()
for f in b.glob(name+'*'):f.unlink()
squeeze(name,s,618,65980)
t=(b/(name+'_min.cpp')).read_text();sys.path.insert(0,str(d));from fixpre import fixpre;t=fixpre(t,eval((b/(name+'_min.map')).read_text()));(b/(name+'_min.cpp')).write_text(t)
print(name,len(t.encode()),'crlf',len(t.encode())+t.count('\n'))
assert len(t.encode())+t.count('\n')<=65536
dest=Path('versions/compact')/(name+'.cpp');shutil.copyfile(b/(name+'_min.cpp'),dest)
r=sp.run(['g++-16','-O2','-std=c++23',str(dest),'-o',str(d/(name+'_rel'))],capture_output=True,text=True);print(r.stderr[-600:] if r.returncode else 'compiled')
