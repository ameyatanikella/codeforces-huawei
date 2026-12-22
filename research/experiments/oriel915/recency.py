from bench import *
def analyze(tag,pattern):
 data=collections.defaultdict(lambda:[0]*5)
 for p in (B/tag).glob('*_'+pattern+'.out.log'):
  for line in p.read_text().splitlines():
   if not line.startswith('b '):continue
   q,*v=map(int,line.split()[1:]);g=(q-1)%10;method=((q-1)//10)%2;stage=(q-1)//20
   if not q:continue
   key=(stage,method,g)
   data[key]=[a+b for a,b in zip(data[key],v)]
 print(tag,pattern,'Each entry = cumulative % of accepted moves for which every new link had been broken within N accepted moves, and % of later route sightings')
 print('stage method      n    TTL  2   4   8  16  32  64 128 256 1024  big | @32 accepted/added/final/rejected/survived %')
 for i in range(5):
  for j in range(2):
   v=[data[i,j,k]for k in range(10)]
   su=list(map(sum,zip(*v)))
   small=list(map(sum,zip(*v[:5])))
   if not su[0]:continue
   print(i,'chain 'if j else'direct',sum(t[0] for t in v),*['%4.0f'%(100*sum(w[0]for w in v[:k+1])/su[0])for k in range(10)],'|',*['%4.1f'%(100*a/max(1,b))for a,b in zip(small,su)])
if __name__=='__main__':analyze(*sys.argv[1:])
