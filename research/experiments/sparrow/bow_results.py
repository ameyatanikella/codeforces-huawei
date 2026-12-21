from release_pairs import *
b=Path('bin/sparrow')
def show(tags):
 q=defaultdict(list)
 for t in tags:
  for row in csv.DictReader((d/(t+'.csv')).open()):
   if not row['name'].startswith('bow:'):continue
   assert float(row['points'])>0 and float(row['time'])<3,(t,row)
   f=b/t/(row['case']+'_'+row['name']+'.log')
   lines=[l for l in f.read_text().splitlines()if l.startswith('bow ')]
   assert len(lines)==2,(t,row,lines)
   for i,line in enumerate(lines):
    mask,it,ac,rev,tries,choices,scan,wins,tests,records=map(int,line.split()[1:])
    assert int(row['name'].split(':')[1])==mask and rev==i
    assert 0<=records<=wins<=choices<=tries<=it and choices<=scan and scan>=tests>=0
    q[mask,i].append([it,ac,tries,choices,scan,wins,tests,records])
 print('audited',sum(len(v)for k,v in q.items())//2,'runs',sum(r[6]for v in q.values() for r in v),'gap tests')
 print('mask direction stepsM  pairs  scanned  accepted  checked  records')
 for (k,i),v in sorted(q.items()):
  it,ac,tries,choices,scan,wins,tests,records=map(st.mean,zip(*v))
  if not choices:continue
  if k&65536 or k in [0,1,3,17,33,49,97,8193,16385,16417,32768]:
   print('%6d %2d %6.2f %7d %8d %8.2f %7d %6.3f'%(k,i,it*1e-6,choices,scan,wins,tests,records))
 if any(k&65536 for k,i in q):
  for j in range(2):assert sum(x[6]for (k,i),v in q.items()for x in v if i==j)>100
 else:assess(tags,['dunlin_min','coot_min','egret_min','drongo_min','kiwi_min','coucal_min','stork_min','mallard_min','v36d','v38_original']+['bow:'+str(k)for k,i in sorted(q)if not i])
if __name__=='__main__':show(sys.argv[1:])
