import statistics as st,sys,csv,collections as co
d=co.defaultdict(list);g=co.defaultdict(list)
for r in csv.DictReader(open(sys.argv[1])):
 k=r.pop('file')
 v={a:float(b)for a,b in r.items()};b=int(v['b'])
 if v['same']>.985:continue
 d[b].append(v);g[int(k.split('_')[1]),b].append(v)
def show(z,cols):
 print('bucket n',*cols)
 for i,rs in sorted(z.items()):
  def mean(k):return round(st.mean(v[k]for v in rs),4)
  print(i,len(rs),*map(mean,cols))
show(d,'temp illegal heat agree other rare tofinal motion edit shift big turn new useful jumps freeze settle settleBig settleSmall end'.split())
show({i:a for (i,b),a in g.items()if b==13},'same dist final temp illegal heat agree edit new useful freeze settleBig'.split())
