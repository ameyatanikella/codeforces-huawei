from collections import defaultdict
from pathlib import Path
from statistics import mean
import csv,random
def paired(label,names,candidate,control):
 d=defaultdict(dict)
 for name in names:
  for row in csv.DictReader(open(name)):
   assert row['valid']=='1'
   k=(row['family'],row['file'],name)
   assert row['arm']not in d[k]
   d[k][row['arm']]=float(row['points'])
 for group in ['profiles','unplanted','controlled','all']:
  p=defaultdict(list);obs=[]
  for k,r in d.items():
   g=('profiles' if k[0].startswith('proxy') else 'unplanted' if k[0]in ('ind','mix','risk','tight','block')else 'controlled')
   if group not in ('all',g):continue
   diff=r[candidate]-r[control];obs.append(diff)
   p[k[1].split('_')[1] if g=='profiles' else k].append(diff)
  if not obs:continue
  est=25*mean(obs)
  se=25*(len(p)/(len(p)-1)*sum((sum(z)-len(z)*est/25)**2 for z in p.values()))**.5/len(obs)
  print(label,candidate,control,group,len(obs),round(est,5),round(se,5),'WLT',sum(a>0 for a in obs),sum(a<0 for a in obs),sum(a==0 for a in obs))
paired('two batches',['confirm.csv','fast.csv'],'v27','v26b')
paired('speed',['fast.csv'],'v27b','v27')
paired('second',['fast.csv'],'v27b','v26b')
