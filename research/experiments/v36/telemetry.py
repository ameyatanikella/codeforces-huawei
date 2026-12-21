import csv,statistics as s,os,sys,collections as co
from pathlib import Path
base=Path(os.environ['D']);name,arm=sys.argv[1:]
d=co.defaultdict(list)
csvs={r['file']:float(r['points'])for r in csv.DictReader(open(name+'.csv'))if r['arm']==arm}
for path in sorted((base/name).glob('*_'+arm+'.err')):
 k=path.name.split('_'+arm+'.err')[0]
 n=int(k.split('_N')[1])
 if k not in csvs or n<250:continue
 a=[list(map(float,l.split()[1:])) for l in path.read_text().splitlines()if l.startswith('T ')]
 for x,y in zip(a,a[1:]):
  i=int(y[0]);dc=y[2]-x[2];f=y[16];final=csvs[k]
  d[i].append([(y[1]-x[1])/1000,dc,y[3]-x[3],y[4]-x[4],y[6]-x[6],n-y[7],(n-y[7])/max(1,dc),y[10],y[12],y[13],y[14],final-f,final-y[17]])
print('t kthous accepted attempts success ok change ratio violations T pressure adj left-best left-now')
for j,v in d.items():
 print(j,*[round(s.mean(q),4)for q in zip(*v)])
