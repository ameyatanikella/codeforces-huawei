import csv,statistics as st,collections as co,sys,math
name=sys.argv[1]
r=co.defaultdict(dict)
for z in csv.DictReader(open(name+'.csv')):
 a=z['arm']
 if not a.startswith('frame:CODE=') or a.count(':')!=1:continue
 r[z['file']][int(a.split('=')[1])]=z
for size,func in [('all',lambda n:True),('large',lambda n:n>=430)]:
 for bit in range(1,8):
  effects=co.defaultdict(list)
  for k,a in r.items():
   if not func(int(k.split('_N')[1])):continue
   b=a[0]
   g,e,c,d=[],[],[],[]
   for j,q in a.items():
    w=1 if ((j&bit).bit_count()&1) else -1
    v=float(q['points']);u=float(b['points']);z=v-u
    v0=z/math.log1p(z/u)if z and min(u,v)>0 else u
    co0=(int(b['cost'])-int(q['cost']))*v0/float(q['B'])
    ri0=.002*(float(b['E'])-float(q['E']))*v0
    g.append((z-co0-ri0)*w);e.append(ri0*w);c.append(co0*w);d.append(z*w)
   effects[k.split('_')[1]].append([50*st.mean(x)for x in [d,g,c,e]])
  av=[list(map(st.mean,zip(*arr)))for arr in effects.values()]
  print(size,bit,*[round(st.mean(x),5)for x in zip(*av)],'se',round(st.stdev(v[0]for v in av)/len(av)**.5,5))
