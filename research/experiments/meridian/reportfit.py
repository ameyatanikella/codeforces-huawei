import sys,math,statistics as st
from collections import defaultdict
from array import array
from pathlib import Path
D=Path(__file__).parent
B=Path('bin/meridian')
def fit(child,wt,group):
 t=(D/'fit1.txt').read_text()
 for s in t.splitlines():
  if s.startswith(f'weights {child} {wt} {group} '):
   return {int(k):float(x)for k,x in (v.split('=')for v in s.split()[4:])}
 raise KeyError('No model')
def data():
 for i in range(0,65,5):
  x=array('f');x.frombytes((B/'branchsample'/(str(i)+'.dat')).read_bytes())
  for j in range(0,len(x),40):yield i,x[j:j+40]
def compare(child):
 models=[None]+[fit(child,q,m)for q in (0,1)for m in (1,3,4)]
 groups=defaultdict(list)
 out=defaultdict(list)
 for i,r in data():
  if r[3]==0 and child or not child and r[3]!=0:continue
  groups[i,int(r[0]*7),min(int(r[3]),4)].append(r)
 print('child',child,'rows',sum(map(len,groups.values())))
 for i,model in enumerate(models):
  top=cost=win=pos=auc=total=0
  for key,rows in groups.items():
   if len(rows)<10:continue
   if not model:rows.sort(key=lambda r:-r[13])
   else:rows.sort(key=lambda r:-sum(r[j]*w for j,w in model.items()if j!=39))
   n=len(rows)//4
   before=0
   for k,r in enumerate(rows):
    if k<n:
     top+=1;win+=r[36];cost+=.47+.53*r[37];pos+=int(r[36]and r[39]>0)
    if r[36]:before+=1
    else:auc+=before
   total+=before*(len(rows)-before)
  print('model',i,'AUC %.4f win %.4f win/cost %.4f improved/cost %.4f'%(auc/total,win/top,win/cost,pos/cost))
if __name__=='__main__':compare(1);compare(0)
