from paired import *
b=Path('bin/sparrow')
def names():
 return [0,8388608,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,65536,131072,262144,524288,1048576,2097152,4194304,1+512,1+512+4,1+512+8,1+512+16,1+512+32,1+128+512,4+16,8+16,8+2048,16+2048,1+16+32768,1+16+65536,1+16+131072,1+16+524288,1+16+4194304]
def summary(tags):
 groups=stack(tags,'dunlin_min')
 count=0;byMode=defaultdict(list)
 for (tag,case),scores in groups.items():
  for name in scores:
   if not name.startswith('hinge:'):continue
   path=b/tag/(case+'_'+name+'.log')
   row=next(l.split()for l in path.read_text().splitlines()if l.startswith('hinge '))
   m,it,ac,n,h,x,t,y,u,v,a,j,i,c=map(int,row[1:-1])
   assert m==int(name.split(':')[1]) and c<=u<=y<=t and v>=a>=max(i,j) and n>=h and ac>=a
   if m&16777216:assert c==y
   if not m:assert n==0
   count+=c;byMode[m].append([it,n,h,x,t,y,u,v,a,j,i,float(row[-1])])
 print('checked',count,'trials',sum(map(len,byMode.values())),'routes')
 print('mode, million annealing iterations, calls seeds steps trials connected priced competitive accepted deep good seconds')
 for m in [0,8388608,1,2,4,8,16,32,512,513,529,4194304,16777216,16777224,16777249]:
  if m not in byMode:continue
  it,*row,t=map(st.mean,zip(*byMode[m]))
  print('%8d %.2f'%(m,it/1.e6),' '.join('%.0f'%x for x in row),'%.4f'%t)
 if not count and any(m&16777216 for m in byMode):raise ValueError('empty audit')
if __name__=='__main__':summary(sys.argv[1:])
