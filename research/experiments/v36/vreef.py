exec(open('reach.py').read().split('fixorbit(rates)')[0])
rates.update(drop=2.7)
fixorbit(rates,diagnostics=False)
tmp=measure()
