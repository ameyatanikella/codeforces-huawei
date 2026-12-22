#!/usr/bin/env python3
"""pack.py SRC OUT [--target T] : minify a readable solver for the judge into opus915/OUT.cpp (Windows header unless SRC is a fixed-work build)."""
import sys,os,re,subprocess as sp,inspect
from pathlib import Path
R='/Users/ameya/Downloads/files/';H=R+'research/experiments/opus915/'
src,name=sys.argv[1:3];tgt=sys.argv[sys.argv.index('--target')+1] if '--target' in sys.argv else 'avx2,bmi,bmi2,lzcnt,popcnt'
s=(Path(H)/src).read_text();os.chdir(R);sys.path.insert(0,'research/experiments/sparrow')
import light
from light import b
nm='opus_'+name
for f in b.glob(nm+'*'):f.unlink()
code=inspect.getsource(light.squeeze).replace(' assert ps.cr(result)<=65536\n','')
exec(inspect.getsource(light.small).replace("'0123456789abcdefghijklmnopqrstuvwxyz'","'0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ'"),light.__dict__)
exec(code,light.__dict__);light.squeeze(nm,s,int(os.environ.get("SA","618")),int(os.environ.get("SB","64700")))
t=(b/(nm+'_min.cpp')).read_text();m=eval((b/(nm+'_min.map')).read_text());sys.path.insert(0,'research/experiments/915_throughput');import fixpre as fp;fp.NAMES+=['halves','peak16','VC'];t=fp.fixpre(t,m)
Path(H+name+'.map').write_text(repr(m))
def cut(s,a,b):return s[s.index(a):s.index(b,s.index(a))]
k=t.rindex('static double elapsed()') if 'GetProcessTimes' in t else t.index('static double FT=0;')
fixed='GetProcessTimes' not in t
if fixed:i=t.index('\n',k)+1
else:i=t.index('#endif\n',k)+7
head,body=t[:i],t[i:];rest=head[head.index('#if defined(__GNUC__)'):]
g=cut(rest,'#pragma GCC optimize','#else');u=cut(rest,'using namespace std;','#if defined(__x86_64__)')
x=rest[rest.index('#if defined(__x86_64__)'):];x=cut(x,'#pragma GCC target','#else').replace('#endif\n','').replace('avx2,bmi,bmi2,lzcnt,popcnt',tgt)
if fixed:z=t[k:i]
else:
    z=cut(rest,'extern "C" __declspec','#else');e=rest[rest.index('static double elapsed()'):rest.rindex('static double elapsed()')];z+=e[:e.index('#else')]
q='#include <bits/stdc++.h>\n'+g+u+x+z+body
n=len(q.encode())+q.count('\n');Path(H+name+'.cpp').write_text(q);print(name,'bytes with CRLF',n,'OK' if n<=65536 else 'TOO BIG')
