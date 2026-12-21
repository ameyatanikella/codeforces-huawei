import csv,math,collections
def read(fn,arm):
 d=collections.defaultdict(dict)
 for x in csv.DictReader(open(fn)):
  if x['arm']in (arm,'v27b'):
   d[x['file']][x['arm']]=x
 assert len(d)==25
 result=[]
 for k,r in d.items():
  a,b=r['v27b'],r[arm];assert b['B']==a['B']
  p,t=float(a['points']),float(b['points'])-float(a['points'])
  w=t/math.log1p(t/p) if t else p
  e=.002*(float(a['E'])-float(b['E']))*w;c=(int(a['cost'])-int(b['cost']))/float(a['B'])*w
  result.append([t-c-e,c,e,t])
 print(fn,arm,*['%.5f'%sum(x)for x in zip(*result)],'saved cost',sum(x[1]>0 for x in result),'reduced risk',sum(x[2]>0 for x in result),'both',sum(min(x[1:3])>0 for x in result))
if __name__=='__main__':
 print('batch, arm, quality, cost, risk, net, counts')
 for m in ['v28','v28b','v28c']:read('holdout.csv',m)
 read('held_d.csv','v28d')
