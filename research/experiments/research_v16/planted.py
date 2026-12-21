import sys,genx,numpy as np
from inst import *
off=7770001
man={l.split()[0]:l.split() for l in open('../research_v5/hard/fpset.manifest') if l.strip() and not l.startswith('#')}
for name in sys.argv[1:]:
    _,n,s,*k=man[name]; txt=genx.make(int(n),str(int(s)+off),genx.parse(k)); h,g=genx.LAST
    path='../research_v11/dev/fp/%s.in'%name; assert open(path).read()==txt
    I=load(path); eg=evaluate(I,g); eh=evaluate(I,h)
    import glob
    print(name,'planted g: pts %.4f F %.5f cB %.4f G %.0f E %.2f | h: pts %.4f'%(eg['pts'],eg['F'],eg['cB'],eg['G'],eg['E'],eh['pts']))
    pl=set(zip(g[:-1],g[1:])); pl={(a,b) for a,b in pl if I['S'][a,b]>=95 and I['R'][a,b]<=0.02}
    for r in sorted(glob.glob('out/%s.v15.*'%name)):
        o=route(r)
        if len(o)<2: continue
        e=evaluate(I,o); L=set(zip(o[:-1],o[1:]))
        print('   %-28s pts %.4f F %.5f cB %.4f G %.0f E %.2f planted-used %d/%d'%(r[4:],e['pts'],e['F'],e['cB'],e['G'],e['E'],len(L&pl),len(pl)))
