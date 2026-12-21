import csv,statistics as st,math,collections as co,sys
from pathlib import Path
def read(fn):
 d=co.defaultdict(dict)
 for row in csv.DictReader(open(fn)):
  assert row['valid']=='1'
  d[row['family'],row['file']][row['arm']]=float(row['points'])
 return d
f=read('final.csv');s=read('second.csv')
assert len(s)==125 and len(f)==200
assert all(len(w)==4 for w in s.values())
def rate(m):return st.mean(m)*25
def diff(d,a,b):return [z[a]-z[b] for z in d.values()]
def report(d):
 for a,b in [('v22','v20'),('v22','v21')]:
  t=diff(d,a,b)
  print(a,b,len(t),round(rate(t),4),round(st.stdev(t)*25/math.sqrt(len(t)),4),sum(v>1e-8 for v in t),sum(v< -1e-8 for v in t),sum(abs(v)<=1e-8 for v in t))
def select(d,tag):return {k:v for k,v in d.items()if k[0].startswith(tag)}
def pair(d):return {**{('a',k[0],k[1]):v for k,v in select(f,d).items()},**{('b',k[0],k[1]):v for k,v in select(s,d).items()}}
for tag in ('','proxy','other','shift'):
 print('Combined',tag);report(pair(tag))
print('second');report(s)
x=diff(s,'dual','v22');r=rate(x);se=25*st.stdev(x)/len(x)**.5
print('Dual gain, standard error, qualified',r,se,r>=max(.25,se*2) and rate(diff(select(s,'proxy'),'dual','v22'))>0)
def row(d):
 cols=[rate([z[a]for z in d.values()])for a in ('v20','v21','v22','dual')]
 return '| '.join([str(len(d)),*[f'{m:.3f}'for m in cols],f'{cols[-1]-cols[2]:+.3f}'])
with open('table.md','w')as t:
 print('''\n| Second fresh set | n | v20 | v21 | v22 | Matching variant | Variant − v22 |
|---|---:|---:|---:|---:|---:|---:|''',file=t)
 for key,name in [('proxy','Primary proxies'),('other','Alternate profiles'),('shift','Broader shifts'),('','All')]:
  print(f'| {name} | {row(select(s,key))} |',file=t)
 print(f'\nThe standard error of the overall paired difference was {se:.3f} points per 25.',file=t)
 z=pair('')
 print(f'\nAcross the two fresh sets together, the frozen version changed the score by {rate(diff(z,"v22","v20")):+.3f} per 25 relative to v20 and {rate(diff(z,"v22","v21")):+.3f} relative to v21. The combined 325 cases have different family weights from the judge. All 1,100 solver outputs across those fresh sets were valid.',file=t)
