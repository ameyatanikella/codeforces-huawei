"""Mixing rate for the two walks and points against equal-budget runs."""
from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 rows=defaultdict(dict)
 for t in tags:
  with (d/(t+'.csv')).open()as f:
   for r in csv.DictReader(f):
    n=r['name'];c=r['case'];s=float(r['points'])
    assert s>0,(t,c,n)
    if not n.startswith('equinox:'):continue
    seq=next(l for l in(b/t/(c+'_'+n+'.log')).read_text().splitlines()if l.startswith('equinox '))
    m,it,ac,started,met,won,take,clones,diff,checked,net=map(float,seq.split()[1:])
    mode=int(n.partition(':')[-1])
    assert mode==m and 0<ac<=it and 0<=won<=met and 0<=take<=met
    if m==0:assert not started and met==0
    if mode&256:assert not take
    if mode&1048576:assert checked>=2*met and not checked%2
    if mode&512:assert met-1<=clones<=met+1
    N=int(c.rsplit('_N',1)[1])
    assert diff<=met*N
    rows[t,c][int(m)&1048575]=[25*s,100*math.log(it),100*math.log(ac),met,won,take,clones,diff/N,checked,net]
 modes=sorted(next(iter(rows.values())))
 assert all(sorted(m)==modes for m in rows.values())
 print(len(rows),'inputs',len(modes),'modes',sum(int(v[8])for r in rows.values()for v in r.values()),'full recalculations')
 print(' mode  meetings better% exchanged% copies different% value gap')
 for m in modes:
  n,w,h,x,u,k,z=map(sum,zip(*(r[m][3:]for r in rows.values())))
  if n:print('%6d %6.1f %6.1f %7.1f %7.1f %7.1f %7.3f'%(m,n/len(rows),100*w/n,100*h/n,x/len(rows),100*u/n,z/n))
 print('contrast gain SE better worse work accepted panels')
 for i,j in [(1,0),(1,256),(512,0),(512,1),(4,1),(4096,1),(2,1),(8,1),(16,1),(32,1),(64,1),(128,1),(1024,1),(2048,1),(8192,1),(16384,1),(32768,1),(65536,1),(4608,512),(4112,4096),(4128,4096),(8704,512),(1025,1),(5120,4096),(12288,4096),(12800,12288)]:
  if i not in modes or j not in modes:continue
  a,l,s=map(list,zip(*([x-y for x,y in zip(r[i][:3],r[j][:3])]for r in rows.values())))
  print('%d/%d %+.4f %.4f %d/%d %+.2f %+.2f'%(i,j,st.mean(a),st.stdev(a)/len(a)**.5,sum(t>1.e-7 for t in a),sum(t< -1.e-7 for t in a),st.mean(l),st.mean(s)),
    ' '.join('%+.3f'%st.mean(r[i][0]-r[j][0]for(t,c),r in rows.items()if t==h)for h in tags))
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','shelduck_min','bufflehead_min','phalarope_min','equinox:0','equinox:1','equinox:4608','equinox:12288'])
if __name__=='__main__':analyze(sys.argv[1:])
