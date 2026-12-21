import sys,csv,math,statistics as st,collections
data=collections.defaultdict(dict)
for r in csv.DictReader(open('bin/cf_local/runs/'+sys.argv[1]+'/scores.csv')):
 data[r['file']][r['arm']]=r
groups=collections.defaultdict(list)
for f,d in sorted(data.items()):
 if len(d)!=4:continue
 a=d['solver_channel'];p=float(a['points']);v=[0.]*4
 for name in ('v38_original','repeat38'):
  b=d[name];q=float(b['points']);x=(p-q)/math.log(p/q) if p!=q else p
  c=x*(int(b['cost'])-int(a['cost']))/int(a['B']);e=x*.002*(float(b['E'])-float(a['E']))
  for i,y in enumerate((p-q,p-q-c-e,c,e)):v[i]+=.5*y
 groups[f[:3]].append(v)
for name,s in sorted(groups.items()):
 print(name,*['%+.4f'%st.mean(e) for e in zip(*s)])
print('WLT',*[sum((x[0]>0)-(x[0]<0)==k for s in groups.values() for x in s) for k in [1,-1,0]])
