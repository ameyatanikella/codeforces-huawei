from pack2 import fixed,shrink,publish,cut,checksize
from seam import *
from baseline import contrast
def short(z,m):
 if m==1:
  pos='   int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);'
  assert z.count(pos)==1
  return z.replace(pos,'''   // The two closures keep different blocks. When retrying this
   // request, try to preserve the most recent block on each side.
   int left=gap,right=gap;
   if(t>=0&&gap>=2)left=max(2,coalBwd[s.p[i-1]]),right=max(2,coalFwd[s.p[j]]);
   int k0=i>j?max(a+1,b-left):max(0,a-left),k1=i>j?min(b-1,a+right):min(N,b+right);''')
 assert m==16
 z=build(z)
 z=cut(z,'struct Near{','// A request i -> j')
 a=z.index('struct Seams{');b=z.index('} seams;',a)
 p=z[a:b]
 p=cut(p,' bool have=false',' void refresh(')
 p=cut(p,'  if(!plan)return;','  int route[')
 p=cut(p,'  if(plan&1){','   x=left[s.p[i-1]]')
 p=cut(p,'\n  }\n  if(plan&128)','  samples+=')
 p=p[:p.index('  samples+=')]+' }\n'
 p=p.replace('int reach=plan&4?11:5;', 'int reach=5;')
 p=p.replace(',plan=0;', ';').replace('if(len<2||!plan)','if(len<2)').replace('  ++steps;','')
 p=p.replace('if(u!=N&&(plan&16))','if(u!=N)').replace('(plan&2?0.:plan&8?.22:.75)','(.75)').replace('(plan&32?.025:.089)','(.089)')
 p=p.replace('  spent+=elapsed()-start;','')
 p=re.sub(r'   if[(]plan&64[)]f=.*','',p)
 z=z[:a]+p+z[b:]
 z=z.replace('  seams.plan=atoi(envs("STUDY","0"));','').replace('t>=0&&seams.plan','t>=0').replace('(seams.plan&1024?4095:16383)','16383')
 z=cut(z,'fprintf(stderr,"seam ',' purse.reset();closeWindows();')
 assert not any(t in z for t in ['STUDY','plan&','seams.plan','fprintf(stderr'])
 assert z.count('{')==z.count('}')
 return z
def batch():
 return {'pathlk06':short(base(),1),'pathlk07':short(base(),16),'pathlk08':short(fixed(shrink(33,'all'),'msb'),1)}
def test():
 x=batch()
 publish(x,goal=66290)
 tags=[]
 for name,group,seed,tl in [('lkcut_a','eleven',713531,2.64),('lkcut_b','twelve',713531,3.40)]:
  trial(name,group,1,list(x)+['judge403035776'],tl,seed);tags.append(name)
  report(tags,list(x));data(tags,list(x))
if __name__=='__main__':test()
