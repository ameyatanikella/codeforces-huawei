"""Assemble clean candidates from the frozen v27b source with the v36 generation passes."""
exec(open("core36b.py").read())
rep('Multi-Agent Collaboration Routing v36b.', 'Multi-Agent Collaboration Routing v36c.')
def fast_index(rows=2520,capacity=9216,seconds=.032):
    rep(' int a[505],b[505],n=0;', ' int a[505],b[505],n=0,miss=0;')
    rep('    for(int j=0;j<m;j++){\n\n     int z=eligible[j];','    for(int j=0;j<m;j++){\n     ++steps;\n     int z=eligible[j];')
    exec(open('indexDP.py').read(),globals())
    projected_index((max(2048,rows+1),capacity,8192))
    rep(' int n=0,miss=0;', ' int n=0;')
    rep('     ++steps;','')
    add(' int n=0;\n int size=1540;', ''' // For a one-element difference, one of four hashes is invariant.
 // Its bucket generates all possible arrivals for that element's
 // group. The full signature checks them before the DP relaxation.''')
    rep(' int size=1540;', ' int size='+str(rows)+';')
    rep('tm+TL*.028', 'tm+TL*'+str(seconds))
def changeover(kind=1,displacement=.75):
    if kind not in [1,2,3]:raise ValueError(kind)
    a=inc('onset')
    a=a[:a.index(' int style=')] + a[a.index(' void observe'):]
    level=[0,.07,.31,.147][kind]
    a=a.replace('average*','.2*').replace('travel*.75',str(displacement*.75))
    a=a.replace('style==2?turn:style==3?sqrt(nov*turn):nov',['','nov','turn','sqrt(nov*turn)'][kind])
    a=a.replace('style&&switched<0&&fraction>=start&&(detect<level||fraction>=last)',f'switched<0&&fraction>=.18&&detect<{level}')
    a=a.replace('turn=1.,nov=1.,response=1.,switched=-1.','turn=1.,nov=1.,response=1.,switched=-1.')
    add('static void anneal(State&s,RNG&rng,double deadline',a.rstrip()[:-1]+' flow;')
    rep('nextK=30;stepK=5;origin=0.469;', 'nextK=30;stepK=5;origin=.49;')
    rep('startCredit=origin+.01,','')
    rep('fraction>=startCredit','fraction>=origin+.01')
    add('   if(mainPass&&shortlist)net.save(s,frac);','   if(mainPass&&shortlist&&!(iters&16383))flow.observe(s,frac);')
    rep('    if(ema<0)ema=ratio;','    if(mainPass&&shortlist)ratio*=flow.response;\n    if(ema<0)ema=ratio;')
