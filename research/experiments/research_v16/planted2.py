import sys,genx,numpy as np,glob
from inst import *
off=7770001
for fam,man in (('hard','hardset'),('fp','fpset')):
  M={l.split()[0]:l.split() for l in open('../research_v5/hard/%s.manifest'%man) if l.strip() and not l.startswith('#')}
  for name in sys.argv[1:]:
    if name not in M: continue
    _,n,s,*k=M[name]; P=genx.parse(k); txt=genx.make(int(n),str(int(s)+off),P); h,g=genx.LAST
    path='../research_v11/dev/%s/%s.in'%(fam,name); assert open(path).read()==txt
    I=load(path); eg=evaluate(I,g)
    pos=np.empty(len(g),int); pos[g]=np.arange(len(g))
    viol=sum(pos[a]>=pos[b] for a,b in I['E']); wv=sum(not(I['W'][a][0]<=pos[a]+1<=I['W'][a][1]) for a in range(len(g)))
    print(name,'plant=%.1f g: pts %.4f cB %.4f G %.0f E %.2f prec-viol %d win-viol %d'%(P['plant'],eg['pts'],eg['cB'],eg['G'],eg['E'],viol,wv))
    pl={(a,b) for a,b in zip(g[:-1],g[1:]) if I['S'][a,b]>=95 and I['R'][a,b]<=0.02}
    for r in sorted(glob.glob('out/%s.v15.*'%name)):
        o=route(r)
        if len(o)<2: continue
        e=evaluate(I,o); L=set(zip(o[:-1],o[1:]))
        print('   %-24s pts %.4f cB %.4f G %.0f E %.2f planted-used %d/%d'%(r[4:],e['pts'],e['cB'],e['G'],e['E'],len(L&pl),len(pl)))
