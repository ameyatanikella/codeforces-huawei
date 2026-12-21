from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 a=load(tags);diag=defaultdict(list)
 for tag in tags:
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   k=r['name']
   assert float(r['points'])>0,(tag,r)
   if not k.startswith('barrier:'):continue
   path=b/tag/(r['case']+'_'+k+'.log')
   line=next(l.split()for l in path.read_text().splitlines() if l.startswith('barrier '))
   m,it,asked,opened,tested,legal,direct,deep,landed,high,audits=map(int,line[1:])
   assert int(k[8:])==m and it>0 and asked>=opened>=direct+deep>=landed
   assert tested>=legal>=direct+deep and direct+landed>=high
   if m&4096:assert audits>=direct+landed
   diag[m].append((it,asked,opened,tested,legal,direct,deep,landed,high,audits))
 print('results',len(a),'checks',sum(v[-1]for r in diag.values()for v in r))
 print('mode    n   iter.M   opened  repairs   deep   wins   records    score    SE   improved')
 for m in sorted(diag):
  it,asked,opened,tested,legal,direct,deep,landed,high,audits=map(sum,zip(*diag[m]))
  k='barrier:'+str(m);q=[compare_pair(v[k],v['kagu_min'])[0]for v in a.values()if k in v]
  assert len(q)==len(a)
  print('%5d %3d   %6.2f  %7d  %7d %6d %6d %8d  %+.3f %.3f %2d'%(m,len(q),it/len(q)/1e6,opened,direct,deep,landed,high,st.mean(q),st.stdev(q)/len(q)**.5,sum(x>1e-7 for x in q)))
 print('Nonzero repair outputs',sum(v[5]+v[7]for r in diag.values()for v in r))
 assess(tags,['dunlin_min','spinnaker','v38_original','v36d'],'kagu_min')
if __name__=='__main__':analyze(sys.argv[1:])
