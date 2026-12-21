import csv,collections as co,statistics as st
d=co.defaultdict(list)
for r in csv.DictReader(open("resc1.csv")):
 if not r['arm'].startswith('rescue:WIDTH=138') or r['phase'] not in ['3','4','5']:continue
 i=int(r['key'].split('_')[1]);v=float(r['full'])
 d[i].append([int(r['pen']),float(r['raw'])-v,float(r['beam'])-v,max(0,float(r['beam'])-v)])
print('t violation raw beam winner')
for k,v in sorted(d.items()):
 print(k,*[round(st.mean(a),4)for a in zip(*v)])
