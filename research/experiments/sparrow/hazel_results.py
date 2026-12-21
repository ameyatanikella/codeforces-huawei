from paired import *
b=Path('bin/sparrow')
def modes():
 return sorted(set([0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,65536,131072,262144,524288,1048576]+[a+j for a in [0,4,8,16]for j in [1,2,32,128,256,4096,8192,16384,32768,65536,131072]]))
def summary(tags):
 groups=stack(tags,'loon_min')
 count=0;byMode=defaultdict(list)
 for (tag,case),scores in groups.items():
  for name in scores:
   if not name.startswith('hazel:'):continue
   path=b/tag/(case+'_'+name+'.log')
   row=next(l.split()for l in path.read_text().splitlines()if l.startswith('hazel '))
   m,it,ac,n,c=map(int,row[1:6]);fractions=list(map(float,row[6:]))
   assert m==int(name.split(':')[1])and len(fractions)==20 and n>0 and 0<=ac<=it
   if m&2097152:assert c==n
   count+=c;byMode[m].append([it,ac,n]+fractions)
 print('checked',count,'updates',sum(map(len,byMode.values())),'routes')
 for m in [0,1,2,4,8,16,256,512,1024,2048,1048576,2097152]:
  if not m in byMode:continue
  it,ac,n,*row=map(st.mean,zip(*byMode[m]))
  print('%7d it %.2f acceptedK %.1f short / long / changed'%(m,it/1.e6,ac/.1e4), ' '.join('%.3f'%row[5*q+j] for j in [0,1,2]for q in range(4)))
 def compare(a,b):
  delta=[]
  for r in groups.values():
   names=lambda z:[r['hazel:'+str(k)]for k in z if 'hazel:'+str(k)in r]
   u=names(a);v=names(b)
   if len(a)==len(u)and len(b)==len(v):delta.append(25*(st.mean(u)-st.mean(v)))
  if len(delta)>1:print(a,b,len(delta),'%+.3f (%.3f)'%(st.mean(delta),st.stdev(delta)/math.sqrt(len(delta))))
 for q in [[1048576],[1024,2048],[16],[0],[4096],[8192]]:compare([0,1,2,4,8]if q!=[0] else [128],q)
if __name__=='__main__':summary(sys.argv[1:])
