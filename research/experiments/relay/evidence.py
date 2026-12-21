import csv,math,statistics as st,re
from pathlib import Path
from collections import defaultdict
def parse(p):
 rows=defaultdict(dict)
 for r in csv.DictReader(p.open()):rows[r['file']][r['arm']]=float(r['points'])
 return rows
def metrics(rows,a,b=None,scale=25):
 deltas=[]
 for x in rows.values():deltas.append(x[a]-(x[b] if b else .5*(x['base']+x['repeat'])))
 avg=st.mean(deltas)*scale
 err=st.stdev(deltas)*scale/len(deltas)**.5
 return '%+.4f (%.4f)'%(avg,err)
items=[('first','one','none'),('first','full','one'),('graph1','basic','fixed'),('graph1','twostep','fixed'),('cross','little','plain'),('grids','reset','steady'),('blocks','group','ctrl2'),('money','early','plain'),('legal','more','plain'),('sampling','both','off'),('sparse25','thin','base9')]
items.extend([('ribbons','three','plain'),('weave1','short','plain'),('woven','short','plain')])
for k,a,b in items:
 r=parse(Path('bin/relay')/k/'scores.csv');scale=1 if len(r)==12 else 25
 print('|',k,'|',a,'|',b,'|',metrics(r,a,b,scale),'|',metrics(r,a,None,scale),'|')
