"""tolerant settings tool for the hybrid sources. tun3.py bake SRC OUT "a=1,b=2"  |  tun3.py env SRC OUT  (reads TUNE at run time)"""
import sys,re
T=open('/Users/ameya/Downloads/files/research/experiments/915_throughput/tunable.py').read()
MISS=[]
T=T.replace("if k!=c: raise SystemExit(f'expected {c} found {k}: {a[:80]!r}')","if k!=c: MISS.append((c,k,a[:90]));return")
assert 'MISS.append' in T
T=T.split("if __name__")[0]
G={'__name__':'tunable3','MISS':MISS,'__file__':'tunable.py'}
exec(compile(T,'tunable3','exec'),G);P={**G['P'],**G['EXTRA']}
SK=['l3','q3','f3','lap','knots','path','lam','warp']
def bake(src,out,tune):
    v={k:x[0] for k,x in P.items()}
    for kv in tune.split(','):
        if kv:k,x=kv.split('=');assert k in v,k;v[k]=float(x)
    s=G['build'](src,SK);s=re.sub(r'static double KN\(.*\n','',s,count=1);s=re.sub(r'static const (?:int|double) K_\w+=KN\(.*\n','',s)
    def lit(m):
        k=m[1];x=v[k]
        if P[k][3]:return str(int(x))
        t=f'{x:.4g}';t=t.replace('0.','.',1) if t.startswith('0.') else '-'+t[2:] if t.startswith('-0.') else t
        return ('('+t+')' if x<0 else t) if '.' in t or 'e' in t else (t+'.' if x>=0 else '('+t+'.)')
    s=re.sub(r'\bK_(\w+)\b',lit,s);open(out,'w').write(s)
if __name__=='__main__':
    if sys.argv[1]=='bake':bake(*sys.argv[2:5])
    else:open(sys.argv[3],'w').write(G['build'](sys.argv[2],SK))
    print('patterns not found:',len(MISS))
    for m in MISS:print('  ',m)
