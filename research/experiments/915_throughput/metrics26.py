import csv,sys,statistics as st,collections
for tag in sys.argv[1:]:
 d=collections.defaultdict(list)
 for r in csv.DictReader(open(tag+'.csv')):
  t=r['timing'].split()
  d[r['arm']].append([float(t[7]),float(t[9])]+list(map(float,t[11::2])))
 for a,x in sorted(d.items()):
  print(tag,a,len(x),int(st.mean(v[0] for v in x)),max(v[1] for v in x),[int(sum(z)) for z in list(zip(*x))[2:]])
