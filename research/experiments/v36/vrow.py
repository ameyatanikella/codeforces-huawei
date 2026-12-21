exec(open('reach.py').read().split('fixorbit(rates)')[0])
rates.update(drop=-4)
fixorbit(rates,diagnostics=False)
tmp=measure()
