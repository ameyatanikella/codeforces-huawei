"""Write screening contrasts only on complete panels. Report the two
development sets and the two held-out sets separately."""
from spectrum_holdout import *
import io,contextlib
tags=['spectrumB','spectrumX','spectrumI','spectrumA']
for t in tags:
 n=sum(1 for line in (d/(t+'.csv')).open())-1
 assert n==1275,(t,n)
x,h=design(tags)
assert len(x)==len(h)==1600
a=[r for r in x if r[0][0] in tags[:2]]
c=[r for r in x if r[0][0] in tags[2:]]
with (d/'spectrumReport.txt').open('w')as f,contextlib.redirect_stdout(f):
 print('Changes selected from Broad and Mixed')
 print('Increase candidate scans, apply learned screening and shorten branch failure expiry.')
 print('The slope contrast sums the three first-order effects. It excludes interactions.')
 print('Score changes and family standard errors use 25-case units.')
 print('Log steps and acceptances can be converted with exp(x) minus one.')
 print('Development')
 combined(a)
 print('Independent evaluation on Indigo and Alpine')
 combined(c);forecast(a,c)
 print('Across all four panels')
 evaluate(x,names,tags,'on/off');evaluate(h,pairs,tags,'joint terms')
