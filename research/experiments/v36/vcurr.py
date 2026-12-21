exec(open('reach.py').read().split('fixorbit(rates)')[0])
rates.update(drop=2.4,fan=8,life=1.37,target=2.09,final=.050,blend=.253,credit=.76,widthpool=1540)
fixorbit(rates,diagnostics=False)
tmp=measure()
