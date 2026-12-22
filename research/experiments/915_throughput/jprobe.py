#!/usr/bin/env python3
"""Fixed-work judge probe. usage: jprobe.py VARIANT.cpp OUT.cpp [TL] [STEP]"""
import sys,re,os,shutil
from pathlib import Path
os.chdir('/Users/ameya/Downloads/files')
sys.path.insert(0,'research/experiments/sparrow')
from light import squeeze,b
d=Path('research/experiments/915_throughput')
src,out=sys.argv[1:3];TL=sys.argv[3] if len(sys.argv)>3 else '2.0';step=sys.argv[4] if len(sys.argv)>4 else '2e-4'
s=(d/src).read_text()
i=s.index('#if defined(_WIN32) || defined(MOCK_WIN)');j=s.index('struct RNG{')
s=s[:i]+'static long EC=0;const double JK=1e3/CLOCKS_PER_SEC;\nstatic double elapsed(){return ++EC*%s;}\n'%step+s[j:]
def stub(sig,body):
    global s
    i=s.index(sig);k=s.index('{',i);d0=0;p=k
    while True:
        if s[p]=='{':d0+=1
        if s[p]=='}':
            d0-=1
            if d0==0:break
        p+=1
    s=s[:k]+body+s[p+1:]
for sig,body in [('CW static void mergeChains(','{}'),('CW static void frontierSearch(','{}'),('CW static void exactBudget(','{}'),('CW static bool smallSearch(','{return false;}')]: stub(sig,body)
s=s.replace('static const char*envs(','static double realCPU(){return double(clock()-CPU_START)*1e-3*JK;}\nstatic const char*envs(',1)
a='purse.reset();closeWindows();\n offerBest(s);\n BADN=0;'
assert s.count(a)==1
s=s.replace(a,a+'\n printf("it %ld ac %ld cpu %.3f\\n",iters,accepted,realCPU());')
s=s.replace('atof(envs("ROUTE_TL","4.75"))',TL)
i=s.index(' string buf;\n');s=s[:i]+' printf("end cpu %.3f F %.9f\\n",realCPU(),BEST_F);\n return 0;\n}\n'
n='ttj_'+Path(src).stem
for f in b.glob(n+'*'):f.unlink()
squeeze(n,s,618,65980)
t=(b/(n+'_min.cpp')).read_text();m=eval((b/(n+'_min.map')).read_text())
for f in b.glob(n+'*'):f.unlink()
RA=m.get('readAll','readAll')
sys.path.insert(0,str(d));from fixpre import fixpre;t=fixpre(t,m)
assert t.count(RA+'();')==1,(RA,t.count(RA+'();'))
t=t.replace(RA+'();','synth();T_START=chrono::steady_clock::now();CPU_START=clock();')
macs=[l for l in t.split('\n') if l.startswith('#define ') and len(l.split()[1].split('(')[0])==1]
gen=(d/'synth.cpp').read_text();gen=gen[gen.index('static void synth'):gen.index('int main')].replace('fputs(t.c_str(),stdout);','IN.assign(t.begin(),t.end());IN.push_back(0);IP=0;')
# place the generator before main, outside the alias macros
k=t.rindex('main(');k=t.rfind('}',0,k)+1
t=t[:k]+'\n'+'\n'.join('#undef '+l.split()[1].split('(')[0] for l in macs)+'\n'+re.sub(r'\n\s*','\n',gen)+'\n'.join(macs)+'\n'+t[k:]
(d/out).write_text(t);print(out,len(t)+t.count('\n'))
