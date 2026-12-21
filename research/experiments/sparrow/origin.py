"""Discoveries and restorations represented in the final output."""
from pathlib import Path
import os,sys,statistics as st
from collections import defaultdict
b=Path('bin/sparrow')
labels=['initial','quick','history','fan','fan-hist','Gibbs','random','arch','dual']
def retrieve(tags):
 rows=[]
 for tag in tags:
  for p in sorted((b/tag).glob('*_pedigree.log')):
   case=p.stem.split('_pedigree')[0]
   n=int(case.split('N')[-1])
   records=[]
   for line in p.read_text().splitlines():
    if not line.startswith('life '):continue
    i,j,*stats=map(int,line.split()[1:]);records.append((i,j,stats))
   if not records:continue
   assert sum(q[-1]for i,j,q in records)==sum(q[-2]for i,j,q in records)==n-1
   if os.getenv('PANEL')and int(case[1:3])not in list(map(int,os.getenv('PANEL').split(','))):continue
   rows.append(records)
 return rows
def report(rows,opt=0):
 def label(i,j):
  if opt==1:return '%2d-%2d'%(i*20,(i+1)*20)if i<5 else 'unseen'
  if j>=33:return {33:'prefix',34:'closure',35:'lift',39:'unseen'}[j]
  if j<=8:return labels[j]
  if opt==2:return ('depth0','depth1','depth2-3','depth4+')[((j-9)%4)]
  if opt==3:return labels[1+((j-9)//4)]
  return labels[1+((j-9)//4)]+'-chain'
 agg=defaultdict(lambda:[0]*8)
 for records in rows:
  for i,j,s in records:
   k=label(i,j)
   for t,x in enumerate(s):agg[k][t]+=x
 print('method          trials offered  chain  accepted  links   novel first  last')
 for k,g in sorted(agg.items(),key=lambda t:-t[1][-2]):
  a=[x/len(rows)for x in g];print('%-16s'%k,*['%6.0f'%x for x in a[:6]],*['%5.1f'%x for x in a[6:]])
if __name__=='__main__':
 rows=retrieve(sys.argv[1:]);print(len(rows),'trials')
 for mode in list(map(int,os.getenv('ORDER','0,1,2').split(','))):report(rows,mode)
