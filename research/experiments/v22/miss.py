import statistics as st,csv,math,collections as co
o=co.defaultdict(dict)
for r in csv.DictReader(open('../../results/official_results.csv')):o[r['version']][int(r['test'])]=float(r['points'])
m=co.defaultdict(list)
for r in csv.DictReader(open('../v21/blind_paired_v21.csv')):
 m[int(r['scenario'])].append(float(r['anchored_delta']))
y=[o['v21'][t]-o['v20'][t] for t in range(1,26)];x=[st.mean(m[t]) for t in range(1,26)]
def cor(x,y):return sum((a-st.mean(x))*(b-st.mean(y)) for a,b in zip(x,y))/(len(x)-1)/st.stdev(x)/st.stdev(y)
def v(a,b):return [o[a][t]-o[b][t] for t in range(1,26)]
z=[int(r['time_ms']) for r in csv.DictReader(open('v21_judge.csv'))]
r=v('v20','v17_quarter')
for t in (x,z,r,v('v20','v17_densegate'),v('v20','v15'),v('v17_densegate','v17'),v('v15','v10')):print('corr',round(cor(t,y),4))
print('MAE diff',st.mean(abs(a-b)for a,b in zip(x,y)), 'const',st.mean(map(abs,y)))
for f in ('dose.csv','screen1.csv'):
 arms=co.defaultdict(dict)
 for p in csv.DictReader(open(f)):
  arms[p['arm']][p['file']]=p
 if f.startswith('screen'):continue
 for a,values in arms.items():
  if a=='v20':continue
  ch=[]
  for k,u in values.items():
   c=arms['v20'][k]
   d=math.log(float(u['points'])/float(c['points']))
   w=(int(c['cost'])-int(u['cost']))/int(u['B'])
   e=.002*(float(c['E'])-float(u['E']))
   ch.append([d,d-w-e,w,e])
  print(a,*[round(st.mean(i)*100,3)for i in zip(*ch)])
