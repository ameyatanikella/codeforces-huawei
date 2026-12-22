"""Use only complete pairs. The unit of sampling is an input; the two timed repeats are averaged."""
import collections,csv,statistics as st,math,random,sys
D=collections.defaultdict(dict)
for row in csv.DictReader(open(sys.argv[1]+'.csv')):
 q=float(row['points'])
 if q<=0:raise SystemExit('invalid '+str(row))
 assert row['arm'] not in D[row['case']]
 D[row['case']][row['arm']]=q
families=collections.defaultdict(list)
x=[];y=[]
for c,d in D.items():
 if len(d)<4:continue
 a,b=d['cand']-d['base'],d['cand2']-d['rep']
 families[c.split('/')[1][:3]].append((a+b)*.5)
 x.append(a);y.append(b)
if not x:sys.exit()
n=len(x)
print(n,'inputs',sum(a+b>1e-9 for a,b in zip(x,y)),'wins',sum(a+b< -1e-9 for a,b in zip(x,y)),'losses')
for k,v in sorted(families.items()):print(k,len(v),'%+.5f'%st.mean(v))
if any(len(v)<2 for v in families.values()):sys.exit()
m=sum(st.mean(v) for v in families.values())
se=math.sqrt(sum(st.variance(v)/len(v) for v in families.values()))
R=random.Random(2312)
b=sorted(sum(sum(R.choices(v,k=len(v)))/len(v) for v in families.values()) for _ in range(20000))
print('total %+.5f SE %.5f bootstrap 95%% [%+.5f,%+.5f]'%(m,se,b[500],b[19499]))
print('runs %+.4f %+.4f'%(st.mean(x)*len(families),st.mean(y)*len(families)))
