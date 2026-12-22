import csv,sys,collections
from btune import ref,E
d=collections.defaultdict(dict)
for c,a,y,i in csv.reader(open(E+sys.argv[1]+'.csv')):d[a][c]=float(y)
a=sys.argv[2];q=sorted((y-ref[c],c,y,ref[c]) for c,y in d[a].items() if c in ref)
v=[x for x in q if x[2]>0];n=len(v);m=sum(x[0] for x in v)/n
print(f'{a}: mean {25*m:+.2f} per 25 over {n}, better on {sum(x[0]>0 for x in v)}, invalid {len(q)-n}')
print('worst:',' '.join(f'{c[:-3]}:{x:+.3f}' for x,c,y,r in q[:22]))
print('best:',' '.join(f'{c[:-3]}:{x:+.3f}' for x,c,y,r in q[-12:]))
