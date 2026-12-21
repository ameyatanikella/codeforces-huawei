"""Summarize variation on preliminary data for diagnosing broad solver limitations."""
import sys,csv,math,statistics as st,collections
book=collections.defaultdict(list)
for r in csv.DictReader(open('research/results/official_results.csv')):
 if r['points']:book[r['version']].append(float(r['points']))
a={n:r for n,r in book.items() if len(r)==25}
pool=list(a.keys())
lo=next(i for i,k in enumerate(pool) if k.startswith('dunlin'))
def meanv(rows):return [st.mean(q) for q in zip(*rows)]
def diff(v,b):return [x-y for x,y in zip(v,b)]
b=[a[n] for n in pool[lo:] if sum(a[n])>912.95]
mt=meanv(b)
for group in [(890,896),(900,905),(907,909),(910,911),(911.5,912.35),(912.5,913),(913,913.4),(913.4,913.8)]:
 rows=[r for r in a.values()if group[0]<=sum(r)<group[1]]
 if rows:print(group,len(rows),f'{sum(meanv(rows)):.3f}',' '.join(f'{v:.2f}' for v in diff(mt,meanv(rows))))
print('all',len(a),'current',len(b),st.mean(map(sum,b)))
print('test   mean     stdev   max   previous high - current  max beyond  mean25 change per 913.1-913.8')
r0=meanv([r for r in a.values() if 913<=sum(r)<=913.4])
for i,values in enumerate(zip(*b)):
 q=mt[i];old=max(r[i]for r in a.values())
 print('%2d %7.3f  %.4f   %.3f  %+.3f   %s    %+.3f'%(i+1,q,st.stdev(values),max(values)-q,old-q,max(a,key=lambda n:a[n][i]),q-r0[i]))
