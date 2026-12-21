"""How valuable is each of the two holes a new join can leave?"""
from kagu import *
def price(z,fixed=None):
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 part=(d/'viaduct.inc').read_text()
 if fixed is None:
  part=part.replace('COUNTS','long rows=0,flips=0,checked=0;').replace('RESULT','flips+=entry!=before;')
  part=part.replace('AUDIT','''int before=entry;++rows;
  if((mode&8192)&&!(rows&255)){
   Move a,b;
   if(i<j){a={0,i,i+1,j-1};b={0,i+1,j,j};}
   else{a={0,j,i,i};b={0,j,j+1,i};}
   auto check=[&](Move m,ll c,double gain){
    deltaBlock(s,m);
    if(c!=m.dC||fabs(gain-(m.dGi*.001*s.invQG-m.dEi*.000002))>1e-9)abort();
    ++checked;
   };
   check(a,cu,U);check(b,cv,V);
  }''')
  sub(' propagateWindows();',' propagateWindows();viaduct.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"viaduct %ld %ld %ld %ld %ld\\n",iters,accepted,viaduct.rows,viaduct.flips,viaduct.checked);purse.reset();closeWindows();''')
 else:
  part=part.replace('int mode=0;',f'static constexpr int mode={fixed};').replace('COUNTS','').replace('AUDIT','').replace('RESULT','')
 sub('static double rent;',part+'\nstatic double rent;')
 sub('  int k=count++;\n  while(k&&key[k-1]<value)', '  viaduct.rate(s,u,v,dCu,dCv,du,dv,r,value,entry);\n  int k=count++;\n  while(k&&key[k-1]<value)')
 return z
if __name__=='__main__':
 for n in [None,1,2,3]:
  z=price(kagu(),n);print(n,len(z),flush=True)
  if n is None and 'inspect'not in os.environ:
   p=b/'viaduct.cpp'
   if p.exists():assert p.read_text()==z
   else:p.open('x').write(z)
