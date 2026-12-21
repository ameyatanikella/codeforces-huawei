"""Packed gain, risk and credit. Independent contrasts average all
replicates on a case before taking standard errors across cases."""
from release_pairs import *
b=Path('bin/sparrow')
def summarize(tags):
 rows=defaultdict(dict); tested=0
 for tag in tags:
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   c,k,s=r['case'],r['name'],float(r['points'])
   assert s>0,(tag,c,k)
   if not k.startswith('brass:'):continue
   line=next(l for l in (b/tag/(c+'_'+k+'.log')).read_text().splitlines()if l.startswith('brass '))
   it,ok,clips,fans,up,down,verified,changes=map(int,line.split()[1:])
   m=int(k.split(':')[1])
   assert (verified==clips if m&16384 else verified==0)
   assert it>0 and ok>=0 and 0<=changes<=clips and 0<=up+down<=fans
   if not m&1:assert not(up or down)
   if m&16:assert down==0
   if m&32:assert up==0
   tested+=verified
   rows[tag,c][m&16383]=[25*s,it,ok,clips,fans,up,down,changes]
 modes=sorted(set.intersection(*(set(r)for r in rows.values())))
 assert all(len(r)==len(modes)for r in rows.values())
 if 'brassCheck'in tags:assert tested>0
 print(len(rows),'cases',len(modes),'arms',tested,'verified moves')
 print('contrast     points    SE    win/loss   logWork% logAccept%  by panel')
 def compare(x,y):
  if x not in modes or y not in modes:return
  delta=[r[x][0]-r[y][0]for r in rows.values()]
  work,acc=(st.mean(100*math.log(max(1,r[x][j])/max(1,r[y][j]))for r in rows.values())for j in [1,2])
  print('%4d/%4d %+.4f  %.4f %3d/%3d    %+6.2f   %+6.2f'%(x,y,st.mean(delta),
   st.stdev(delta)/len(delta)**.5,sum(a>1.e-7 for a in delta),sum(a< -1.e-7 for a in delta),work,acc),
   ' '.join('%+.3f'%st.mean(r[x][0]-r[y][0]for(t,c),r in rows.items()if t==u)for u in tags))
 for a,z in [(0,8192),(1,0),(3,0),(5,0),(8,0),(9,1),(9,8),(11,8),(13,8),(17,0),(33,0),(25,8),(41,8),(1,17),(1,33)]:compare(a,z)
 print('mode    chain    fan  up%   down%  chain admitted%')
 for m in modes:
  _,it,ok,clips,fans,up,down,ch=map(sum,zip(*(r[m] for r in rows.values())))
  print('%4d %10d %10d %.4f %.4f %.4f'%(m,clips,fans,100*up/max(1,fans),100*down/max(1,fans),100*ch/max(1,clips)))
 assess(tags,['kagu_min','dunlin_min','spinnaker','v38_original','v36d','swallow_min','merganser_min','rosella_min','brass:0','brass:1','brass:9'])
if __name__=='__main__':summarize(sys.argv[1:])
