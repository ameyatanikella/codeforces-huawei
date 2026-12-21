import statistics as st,csv,collections,math
def get(name):return list(csv.DictReader(open(name+'.csv')))
d=collections.defaultdict(dict)
for r in get('official_results'): d[r['version']][int(r['test'])]=float(r['points'])
print(sorted((sum(v.values()),k) for k,v in d.items())[-4:])
print('oracle',sum(max(a.get(i,0) for a in d.values()) for i in range(1,26)))
x=max(sum(v.values()) for v in d.values())
print('target%',100*(914/x-1),math.log(914/x),'risk',math.log(914/x)/.002)
a=collections.defaultdict(dict)
for r in get('parents'):a[r['instance']][int(r['seed'])]=float(r['points'])
for fam in ['h','f','']:
 c=[p for k,p in a.items() if k.startswith(fam)]
 print('half run pair',fam,100*(sum((max(k[201],k[202])+max(k[203],k[204]))/2 for k in c)/sum(k[205] for k in c)-1))
for mode in ['edge','slot']:
 for fam in ['h','f','']:
  d=[r for r in get('crossover') if r['mode']==mode and r['instance'].startswith(fam)]
  for r in d:
   p=a[r['instance']]
   assert abs(float(r['base'])-max(p[int(r['seed1'])],p[int(r['seed2'])]))<2e-8
  print(mode,fam,len(d),'median shared',st.median(int(r['shared'])/int(r['length']) for r in d),'totals masks/paths/valid/better',*[sum(int(r[k]) for r in d) for k in ('masks','paths','legal','better')],'pairs valid beyond parents and improving',sum(int(r['legal'])>2 for r in d),sum(int(r['better'])>0 for r in d),'gain%',100*(sum(float(r['best']) for r in d)/sum(float(r['base']) for r in d)-1))
