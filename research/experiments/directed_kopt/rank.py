from audit import *
def rank_code():
 z=base()
 c=z[z.index('static vector<vector<int>>preferred;'):z.index('struct LinkHistory{')]
 return harness(c+source('alpha')+source('rank'),'learnRank()')
def process(n,label,which,weights):
 tag='starts'+str(which);group=['one','two'][which-1]
 def op(row):
  name=row['id']
  x=(g/tag/(name+'_startlk.log')).read_text().splitlines()
  a=row['src'].read_bytes()+b'\n'+(g/tag/(name+'_startlk.out')).read_bytes()+b'\n'
  for epoch in (9,16,22,28,32):
   a+=(' '.join(x[epoch].split()[2:])+'\n').encode()
  dst=j/(label+'_'+name+'.bin')
  q=sp.run([g/n],input=a,env=dict(os.environ,SAVE=str(dst),COEF=weights),stdout=sp.PIPE,stderr=sp.PIPE)
  if q.returncode:print(q.stderr[:460]);q.check_returncode()
  return dst,q.stdout.decode().splitlines()
 with ThreadPoolExecutor(6)as pool:res=list(pool.map(op,profiles(group,0)))
 with (k/(label+'.txt')).open('x')as o:
  for p,x in res:
   for v in x:print(p.stem,v,file=o)
 return [v[0]for v in res]
def summary(label):
 raw=[list(map(int,r.split()[1:]))for r in (k/(label+'.txt')).read_text().splitlines()]
 print('epoch  N    raw  bid   alpha   joint   price  fitted   hand: top5')
 for epoch in [-1,0,1,2,3,4]:
  val=[sum(y)for y in zip(*(v[1:]for v in raw if epoch<0 or v[0]==epoch))]
  print(epoch,val[0],*['%.1f'%(100*val[2+i*4]/val[0])for i in range(7)])
  if epoch<0:
   for i in range(7):print('method',i,*['%.1f'%(100*val[p+i*4]/val[0])for p in [1,2,3,4]])
if __name__=='__main__':
 n='lkrank'
 write(n,rank_code());cc(n);cc('fitrank')
 files=process(n,'rtrain',1,'');summary('rtrain')
 res=sp.check_output([g/'fitrank',*files],text=True)
 print(res,flush=True)
 with (k/'coefs.txt').open('x')as file:file.write(res)
 process(n,'rtest',2,res);summary('rtest')
