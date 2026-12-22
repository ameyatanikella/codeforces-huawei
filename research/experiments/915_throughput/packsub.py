#!/usr/bin/env python3
"""packsub.py SRC NAME : pack for the judge. versions/compact/NAME.cpp gets a judge-only header; NAME_local.cpp keeps the portable one and is compiled for local checks."""
import sys,os,re,subprocess as sp
from pathlib import Path
os.chdir('/Users/ameya/Downloads/files');sys.path.insert(0,'research/experiments/sparrow')
import light,packseq as ps
from light import b
d=Path('research/experiments/915_throughput');src,name=sys.argv[1:3];s=(d/src).read_text()
assert not Path('versions/compact',name+'.cpp').exists() or '--again' in sys.argv
if '--again' in sys.argv and Path('versions/compact',name+'.cpp').exists():Path('versions/compact',name+'.cpp').unlink()
for f in b.glob(name+'*'):f.unlink()
import inspect
code=inspect.getsource(light.squeeze).replace(' assert ps.cr(result)<=65536\n','')
exec(inspect.getsource(light.small).replace("'0123456789abcdefghijklmnopqrstuvwxyz'","'0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ'"),light.__dict__)
exec(code,light.__dict__);light.squeeze(name,s,618,65980)
t=(b/(name+'_min.cpp')).read_text();m=eval((b/(name+'_min.map')).read_text());sys.path.insert(0,str(d));from fixpre import fixpre;t=fixpre(t,m)
local=d/(name+'_local.cpp');local.write_text(t)
k=t.rindex('static double elapsed()');i=t.index('#endif\n',k)+7;head,body=t[:i],t[i:]
inc,rest=head[:head.index('#if defined(__GNUC__)')],head[head.index('#if defined(__GNUC__)'):]
def cut(s,a,b):return s[s.index(a):s.index(b,s.index(a))]
g=cut(rest,'#pragma GCC optimize','#else');u=cut(rest,'using namespace std;','#if defined(__x86_64__)')
x=rest[rest.index('#if defined(__x86_64__)'):];x=cut(x,'#pragma GCC target','#else').replace('#endif\n','')
z=cut(rest,'extern "C" __declspec','#else');e=rest[rest.index('static double elapsed()'):k];e=e[:e.index('#else')]
q='#include <bits/stdc++.h>\n'+g+u+x+z+e+body
n=len(q.encode())+q.count('\n');print(name,'bytes with CRLF',n);assert n<=65536
Path('versions/compact',name+'.cpp').write_text(q)
r=sp.run(['g++-16','-O2','-std=c++23',str(local),'-o',str(d/(name+'_rel'))],capture_output=True,text=True);print(r.stderr[-900:] if r.returncode else 'local build compiled')
