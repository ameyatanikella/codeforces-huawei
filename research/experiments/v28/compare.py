from collections import defaultdict
import csv,math,statistics as st
def compare(file,arm,baseline):
 d=defaultdict(dict)
 for x in csv.DictReader(open(file)):
  assert int(x["valid"])==1
  d[x["family"],x["file"]][x["arm"]]=x
 for label in ['profiles','unplanted','controls','all']:
  vals=[]; groups=defaultdict(list);parts=[]
  for k,row in d.items():
   g=('profiles'if k[0].startswith('proxy')else 'unplanted'if k[0]in ('block','ind','mix','risk','tight')else 'controls')
   if g!=label and label!='all':continue
   u,v=row[arm],row[baseline]
   x,y=float(u['points']),float(v['points']);z=x-y
   groups[k[1].split('_')[1]if g=='profiles'else k].append(z);vals.append(z)
   l=z/math.log1p(z/y) if z else y
   cost=l*(int(v['cost'])-int(u['cost']))/int(u['B'])
   risk=l*.002*(float(v['E'])-float(u['E']))
   parts.append((z-cost-risk,cost,risk))
  if not vals:continue
  n=len(vals);j=len(groups);avg=st.mean(vals)
  se=25*math.sqrt(j/(j-1)*sum((sum(t)-avg*len(t))**2 for t in groups.values()))/n
  print(arm,baseline,label,n,round(25*avg,5),round(se,5),sum(x>0 for x in vals),sum(x<0 for x in vals),sum(x==0 for x in vals),*[round(25*st.mean(k),5)for k in zip(*parts)])
if __name__=='__main__':
 for x,y in [('v28','v27b'),('holes','v27b'),('holes','v28')]:compare('confirm.csv',x,y)
