import csv,sys,collections as co,statistics as st,math
for f in sys.argv[1:]:
 groups=co.defaultdict(dict)
 for q in csv.DictReader(open(f+'.csv')):groups[q['file']][q['arm']]=float(q['points'])
 print(f,'arm delta vs v27b v36 (SE) adjusted (SE, WLT)')
 for a in sorted(next(iter(groups.values()))):
  if a not in ['v27b','v20','stages','v36']:
   def gap(b,se=True):
    x=co.defaultdict(list);c=co.Counter()
    for k,row in groups.items():
     d=row[a]-row[b];x[k.split('_')[1]].append(d);c[int(d>1e-8)-int(d<-1e-8)]+=1
    p=[st.mean(v)*25 for v in x.values()]
    return ('%+.3f'%st.mean(p))+(' (%.3f)'%(st.stdev(p)/len(p)**.5)if se else '')+(' %d/%d/%d'%(c[1],c[-1],c[0])if b=='adjusted'else'')
   print(a,gap('v27b',False),gap('v36'),gap('adjusted'))
