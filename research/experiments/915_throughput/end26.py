import csv,sys,collections
d=collections.defaultdict(dict);trials=0;inc=0;s=0;ends=[]
for r in csv.DictReader(open(sys.argv[1]+'.csv')):
 a=r['arm'];c=r['case']
 t=r['timing'].split();ends.append(float(t[9]))
 assert float(r['points'])>0
 d[c][a]=float(r['points'])
 if a=='1':
  trials+=int(t[11]);inc+=int(t[13]);s+=float(t[15])
  if float(t[15])>0:print(c,t[15])
print(len(d),'inputs',trials,'trials',inc,'updates','same-run delta',s,'independent difference',sum(v['1']-v['base'] for v in d.values() if len(v)==2),'max end',max(ends))
