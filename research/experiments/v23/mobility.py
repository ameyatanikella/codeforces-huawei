import statistics as st,csv,sys,collections as co
for fname in sys.argv[1:]:
 d=co.defaultdict(list)
 for x in csv.DictReader(open(fname)):
  if not x['log']:continue
  labs=x['log'].split()[4:10]
  if len(labs)!=6:continue
  stats=[list(map(float,p.split('/')))for p in labs]
  if any(m<=0 for a,b,m in stats):continue
  vals=[int(x['log'].split()[0][2:])/float(x['time'])/1e6]+[b/m for a,b,m in stats]+[stats[-1][1]/max(1,stats[-1][0])]
  d[x['arm']].append(vals)
 print(fname)
 for a,L in d.items(): print(a[:34],*[round(st.median(z),2)for z in zip(*L)])
