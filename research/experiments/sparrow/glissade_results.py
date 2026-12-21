from release_pairs import *
b=Path('bin/sparrow')
def report(tags):
 q=defaultdict(dict)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   n,c,s=r['name'],r['case'],float(r['points']);assert s>0,(t,c,n)
   if not n.startswith('glissade:'):continue
   lines=(b/t/(c+'_'+n+'.log')).read_text().splitlines()
   row=next((l for l in lines if l.startswith('glide ')),None)
   if not row:continue
   it,ac,calls,wins,record,diff,debt,spent,gain=map(float,row.split()[1:])
   assert calls>=wins>=max(record,debt)>=0 and it>=ac>0
   q[t,c][int(n.split(':')[1])]=[25*s,100*math.log(it),100*math.log(ac),calls,wins,record,diff,debt,100*spent/float(r['time']),25*gain]
 modes=sorted(next(iter(q.values())))
 assert all(sorted(g)==modes for g in q.values())
 print(len(q),'cases',len(modes),'variants',int(sum(y[4]for r in q.values()for y in r.values())),'sampled route changes')
 print('mode mean SE W/L log steps log accepted calls changed records edges unpaid time% direct')
 for m in modes:
  a,f,g=map(list,zip(*[[u-v for u,v in zip(r[m][:3],r[0][:3])]for r in q.values()]))
  print('%4d %+.4f %.4f %2d/%2d %+.2f %+.2f'%(m,st.mean(a),st.stdev(a)/len(a)**.5,sum(x>1e-7 for x in a),sum(x< -1e-7 for x in a),st.mean(f),st.mean(g)),*['%.3f'%st.mean(row[m][k]for row in q.values())for k in range(3,10)])
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','gallinule_min','glissade:0'])
if __name__=='__main__':report(sys.argv[1:])
