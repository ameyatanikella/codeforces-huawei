import csv,statistics as st,collections as co,re,sys
for file in sys.argv[1:]:
 a=co.defaultdict(list)
 for r in csv.DictReader(open(file)):
  x=re.search('merge([.0-9]+)/([0-9]+)',r['log'])
  if x and x[2]!='0':a[r['arm']].append(float(x[1]))
 for b,z in a.items():print(b,len(z),'improved',sum(y>0 for y in z),'gain %.4f%% peak %.3f%%'%(100*st.mean(z),100*max(z)))
