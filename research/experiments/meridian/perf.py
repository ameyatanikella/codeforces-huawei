from panel import *
def profile(tag,name='rprof',select=''):
 ans=defaultdict(lambda:[0.]*17)
 n=0
 for p in (B/tag).glob('*_'+name+'.log'):
  if select not in p.name:continue
  lines=p.read_text().splitlines()
  if len(lines)<10:continue
  n+=1
  for row in lines:
   seg,kind,*raw=map(float,row.split())
   for k in [int(seg),4]:
    group=ans[(k,int(kind))]
    for i,v in enumerate(raw):group[i]+=v
 print('samples',n)
 labels='setup bath four fan quick propose rescue chain - root d1-3 deep'.split()
 for k in ([0,1,2,3,4] if not os.getenv('SHORT')else [4]):
  tot=sum(ans[(k,m)][2]for m in range(6))
  if not tot:continue
  print('frac',k,'#k %time mean_ns ok% net/25 incumbent/25 lift/25')
  for m in range(8):
   c,ok,tm,inc,op,length,vis,ps,jo,hi,undo,state,val,tried,gn,best,lift=ans[(k,m)]
   if not c:continue
   scale=32./n*25*36.5
   print(f'{labels[m]:8} {c*.032/n:6.0f} {tm*100/tot:5.2f} {tm/c:5.0f} {100*ok/c:6.2f} {gn*scale:8.1f} {best*scale:7.1f} {lift*scale:6.1f}')
  print('depth turns_k %time length chk wins% valid% window% pass% uniq% rank% undo%')
  for m in range(9,12):
   c,ok,tm,inc,op,length,vis,ps,jo,hi,undo,state,val,tried,gn,best,lift=ans[(k,m)]
   if not op or not vis:continue
   print(f'{labels[m]:7} {op*.032/n:5.0f} {100*tm/tot:4.1f} {length/op:5.1f} {vis/op:4.1f} {100*ok/op:6.1f} {100*ps/vis:6.1f} {100*jo/vis:6.1f} {100*hi/vis:5.1f} {100*state/vis:5.1f} {100*tried/vis:5.1f} {100*undo/op:5.1f}')
if __name__=='__main__':profile(*sys.argv[1:])
