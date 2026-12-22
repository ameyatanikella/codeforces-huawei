from pathlib import Path
s=Path('target24.cpp').read_text()
i=s.index('static void posterior(')
j=s.index('static bool build(State&cur',i)
t=s[i:j].replace('gd.sweep(6,12,8,.6);','gd.nodes();double gr[505];gd.eval(gd.lam,gr);').replace('k+1<N;k++','k+1<N;k+=4').replace('al[gd.slot[a]]/z','4*al[gd.slot[a]]/z')
assert t!=s[i:j]
Path('lean24.cpp').write_text(s[:i]+t+s[j:])
