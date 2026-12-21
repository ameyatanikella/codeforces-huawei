from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 rows=defaultdict(dict)
 for t in tags:
  with (d/(t+'.csv')).open()as f:
   for r in csv.DictReader(f):
    n=r['name'];c=r['case'];s=float(r['points'])
    assert s>0,(t,c,n)
    if not n.startswith('latch:'):continue
    seq=next(l for l in(b/t/(c+'_'+n+'.log')).read_text().splitlines()if l.startswith('latch '))
    m,it,ac,ask,opened,deep,paid,att,direct,later,cont,ck=map(int,seq.split()[1:])
    assert int(n.partition(':')[-1])==m and 0<ac<=it and 0<=later<=direct<=paid<=opened<=ask
    if m&32768:assert ck>=paid
    if m==0:assert ask==0
    if m&64:assert att==0
    if m&128:assert direct==later
    rows[t,c][m&32767]=[25*s,100*math.log(it),100*math.log(ac),ask,opened,deep,paid,att,direct,later,cont,ck]
 modes=sorted(next(iter(rows.values())))
 assert all(sorted(m)==modes for m in rows.values())
 print(len(rows),'inputs',len(modes),'modes',sum(v[-1]for r in rows.values()for v in r.values()),'full recalculations')
 print(' mode   opened deep/open paid%   direct%  late%   pending')
 for m in modes:
  ask,o,h,p,a,u,v,g,x=map(sum,zip(*(r[m][3:]for r in rows.values())))
  if o:print('%6d %7d %7.2f %7.2f %7.2f %7.2f %9d'%(m,o,h/o,100*p/o,100*u/max(p,1),100*v/max(1,u),g))
 print('contrast gain SE better worse work accepted panels')
 for i,j in [(m,0)for m in modes if m]+[(128,64),(128,2),(1,2),(2176,128),(8192,4096),(24576,8192)]:
  if i not in modes or j not in modes:continue
  a,l,s=map(list,zip(*([x-y for x,y in zip(r[i][:3],r[j][:3])]for r in rows.values())))
  print('%d/%d %+.4f %.4f %d/%d %+.2f %+.2f'%(i,j,st.mean(a),st.stdev(a)/len(a)**.5,sum(t>1.e-7 for t in a),sum(t< -1.e-7 for t in a),st.mean(l),st.mean(s)),
    ' '.join('%+.3f'%st.mean(r[i][0]-r[j][0]for(t,c),r in rows.items()if t==h)for h in tags))
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','firecrest_min','flycatcher_min','wagtail_min','latch:0','latch:2','latch:128','latch:2176'])
if __name__=='__main__':analyze(sys.argv[1:])
