import sys,statistics as st,csv,collections as co,math
for f in sys.argv[1:]:
 arm=co.defaultdict(dict)
 for x in csv.DictReader(open(f)):arm[x['arm']][(x['family'],x['file'],x['seed'])]=x
 print(f,'<arm> n | q, c, r | all | min20%,min10% | se, +v21')
 for a in arm:
  if a=='v20':continue
  y=[]
  for k,p in arm[a].items():
   if k not in arm['v20'] or k not in arm['v21']:continue
   t=arm['v20'][k]
   d=math.log(float(p['points'])/float(t['points']))
   w=(int(t['cost'])-int(p['cost']))/int(t['B'])
   e=.002*(float(t['E'])-float(p['E']))
   h=math.log(float(p['points'])/float(arm['v21'][k]['points']))
   y.append([d-w-e,w,e,d,h])
  if len(y)<2:continue
  q,c,r,b,w=[100*st.mean(v) for v in zip(*y)];m=abs(q)+abs(c)+abs(r)
  print(a[:40],len(y),' | ',' '.join('%+.3f'%x for x in [q,c,r,b,b-.2*m,b-.1*m,100*st.stdev(x[3] for x in y)/len(y)**.5,w]))
