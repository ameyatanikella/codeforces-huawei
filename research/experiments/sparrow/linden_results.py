from paired import *
b=Path('bin/sparrow')
audit=33554432
def probeModes():
 return [0,1,2,4,8,16,32,64,128,256,384,512,1024,2048,4096,8192,2097152,4194304,8388608,16777216,67108864,268435456,1073741824]
def modes():
 return sorted(set([0,1,2,4,8,16,32,64,128,256,384,512,1024,2048,4096,8192,16384,32768,65536,131072,262144,524288,1048576,2097152,4194304,8388608,16777216,67108864,134217728,268435456,536870912,1073741824]+[12,13]+[j+k for j in [2,4,16]for k in [128,512,16384,65536,524288]]))
def parse(s):
 row=next(a.split()for a in s.splitlines() if a.startswith('linden '))
 m,it,ac,calls,tries,seen,edges,full,p,impr,a,leg,deep,couple,checked,brute,skip=map(int,row[1:-3])
 dt,g,r=map(float,row[-3:])
 assert 0<=leg<=a<=p<=full and full+skip==tries<=calls and a>=max(deep,couple)
 if m&audit:assert checked==full
 return m,[it,calls,tries,seen,full,p,impr,a,leg,deep,couple,checked,brute,dt,g,r]
def report(tags):
 logs=defaultdict(list);y=defaultdict(list)
 for t in tags:
  with (d/(t+'.csv')).open()as f:
   for row in csv.DictReader(f):
    if 'stats'in row:
     m,z=parse(row['stats']);assert int(row['arm'])==m
     y[m].append(25*float(row['delta']))
    else:
     if not row['name'].startswith('linden:'):continue
     m,z=parse((b/t/(row['case']+'_'+row['name']+'.log')).read_text())
     assert m==int(row['name'].split(':')[1])
    logs[m].append(z)
 print('routes',sum(map(len,logs.values())),'DP audits',sum(x[11]for group in logs.values()for x in group),'enum leaves',sum(x[12]for group in logs.values()for x in group))
 print('mode, trials, feasible, nonidentity, wins, used, legal, multi, adjacent, ms, points vs reference if fixed')
 for m in sorted(logs):
  if m not in [0,1,2,4,8,12,13,16,32,128,256,512,16384,524288,67108864]and not y[m]:continue
  v=list(map(st.mean,zip(*logs[m])))
  t=y[m]
  print(m,' '.join('%.2f'%i for i in v[2:3]+v[4:11]+[v[13]*1000]),('%.4f (%.4f) %d/%d'%(st.mean(t),st.stdev(t)/len(t)**.5,sum(i>1e-6 for i in t),len(t))) if len(t)>1 else '')
if __name__=='__main__':report(sys.argv[1:])
