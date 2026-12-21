exec(open('reach.py').read().split('fixorbit(rates)')[0])
rates.update(target=2.4,final=.067)
fixorbit(rates,diagnostics=False)
tmp=measure()
