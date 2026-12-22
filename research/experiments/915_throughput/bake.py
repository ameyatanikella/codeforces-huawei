#!/usr/bin/env python3
"""bake.py SRC OUT.cpp TUNE : write the settings into the source as plain numbers and leave out unused options"""
import sys,re
from tunable import build,P,EXTRA
src,out,tune=sys.argv[1:4];v={k:x[0] for k,x in {**P,**EXTRA}.items()};isint={k:x[3] for k,x in {**P,**EXTRA}.items()}
for kv in tune.split(','):
    if kv:
        k,x=kv.split('=');assert k in v,k;v[k]=float(x)
skip=[]
if not v['l3']:skip.append('l3')
if not v['q3']:skip.append('q3')
if not v['f3']:skip.append('f3')
if not v['lapm']:skip.append('lap')
if not any(v['h%d'%i] for i in range(1,6)):skip.append('knots')
if not any(v[k] for k in('q1','q2','q3p','q4','q5','w1','w2','w3','w4','w5')):skip.append('path')
if not v['lam']:skip.append('lam')
if not any(v['e%d'%i] for i in range(1,11)):skip.append('warp')
s=build(src,skip)
s=re.sub(r'static double KN\(.*\n','',s,count=1);s=re.sub(r'static const (?:int|double) K_\w+=KN\(.*\n','',s)
def lit(m):
    k=m[1];x=v[k]
    if isint[k]:return str(int(x))
    t=f'{x:.4g}';t=t.replace('0.','.',1) if t.startswith('0.') else '-'+t[2:] if t.startswith('-0.') else t
    return ('('+t+')' if x<0 else t) if '.' in t or 'e' in t else (t+'.' if x>=0 else '('+t+'.)')
s=re.sub(r'\bK_(\w+)\b',lit,s);assert 'K_' not in re.sub(r'\w+K_','',s) or not re.search(r'\bK_\w+',s)
open(out,'w').write(s)
