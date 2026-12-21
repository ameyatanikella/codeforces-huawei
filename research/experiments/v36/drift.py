import csv,statistics as st,collections as co
groups=co.defaultdict(list);inputset=co.defaultdict(list)
for row in csv.DictReader(open('epochread.csv')):
 k=row.pop('file');d={x:float(y)for x,y in row.items()}
 if d['same']>.985:continue
 groups[int(d['b'])//2].append(d);inputset[k,d['seed']].append(d)
print('nontrivial runs',len(inputset))
def get(d,k):return st.mean(x[k] for x in d)
cols='temp illegal heat agree other rare tofinal edit big turn new useful jumps freeze settle settleBig'.split()
print('decile',*cols)
for b,g in sorted(groups.items()):
 print(b,*[round(get(g,k)*(2 if k in ['freeze','settle','settleBig'] else 1),4)for k in cols])
q=list(groups.values())[-1]
print('end agreement seeds, positions, final output',*[round(get(q,k),4)for k in ['same','dist','final']])
for start in [6,10,14,16]:
 def part(ds,k):
  y=sum(float(v[k]) for v in ds)
  return sum(float(v[k]) for v in ds if v['b']>=start)/y if y>0 else 0
 cols=['freeze','settle','settleBig','end']
 print('last',1-start/20,*[round(st.mean(part(g,k)for g in inputset.values()),3)for k in cols])
