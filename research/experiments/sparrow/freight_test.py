from freight import *
from duels import *
def summarize(k):
 A=read([k])
 for v in sorted(n for n in next(iter(A.values()))if n.startswith('freight:')and n!='freight:0'):
  rows=[]
  for t,c in A:
   file=b/t/(c+'_'+v+'.log')
   line,=[q for q in file.read_text().splitlines()if q.startswith('freight ')]
   rows.append(list(map(float,line.split()[1:])))
  a,h,chk,spent=map(sum,zip(*rows))
  if 'Check' in k:assert chk>1000
  print(v,int(a),int(h),int(chk),'ms %.1f'%(1e3*spent/len(A)),flush=True)
 if 'Check'not in k:report([k])
if __name__=='__main__':
 os.environ['PANEL']='1,2,3,5,7,10,13,14,21,25'
 trial('freightCheck','scree',0,['freight:'+str(m+32768)for m in [1,2,34,482,514]],.72,671291)
 summarize('freightCheck');del os.environ['PANEL']
 trial('freightFront','headland',0,['freight:'+str(m)for m in modes],3.39,12345)
 summarize('freightFront')
