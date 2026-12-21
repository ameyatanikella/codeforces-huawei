from swift import *
def hot(z=None,flags=3):
 z=z or lean()
 if flags&1:
  z=one(z,'struct RNG{','HX\nstruct RNG{')
  z=one(z,'CW static void propagateWindows','LX\nCW static void propagateWindows')
  for decl in ['uint64_t next()', 'double dlogqFast(', 'int range(', 'double deltaF(']:
   if z.count(decl)==1:z=z.replace(decl,'__attribute__((always_inline)) '+decl)
 if flags&2:
  for decl in ['bool quick(', 'bool fan(', 'bool run(int from,int to,int sh,int&diff,Reject&reject)const']:
   z=one(z,decl,'__attribute__((always_inline)) '+decl)
 if flags&4:
  z=one(z,'  if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;', '''  if(b-a<=3){
   int r=HIK[a]+c-b+1;if(r>8)return forbidden;
   diff+=weight[a]*max(0,max(r,LOK[a]-c+b-1));
   if(b-a>=2){
    r=HIK[a+1]+c-b+1;if(r>8)return forbidden;
    diff+=weight[a+1]*max(0,max(r,LOK[a+1]-c+b-1));
   }
   if(b-a==3){
    r=HIK[a+2]+c-b+1;if(r>8)return forbidden;
    diff+=weight[a+2]*max(0,max(r,LOK[a+2]-c+b-1));
   }
   if(reject(diff))return forbidden;
  }else if(!run(a,b-1,c-b+1,diff,reject))return forbidden;
  if(c-b<3){
   int r=LOK[b]+b-a;if(r>8)return forbidden;
   diff+=weight[b]*max(0,max(r,HIK[b]+a-b));
   if(c>b){
    r=LOK[b+1]+b-a;if(r>8)return forbidden;
    diff+=weight[b+1]*max(0,max(r,HIK[b+1]+a-b));
   }
   if(c>b+1){
    r=LOK[b+2]+b-a;if(r>8)return forbidden;
    diff+=weight[b+2]*max(0,max(r,HIK[b+2]+a-b));
   }
   if(reject(diff))return forbidden;
  }else if(!run(b,c,a-b,diff,reject))return forbidden;''')
 if flags&8:
  z=one(z,'#pragma GCC optimize("O1")','#pragma GCC optimize("O3","unroll-loops","inline-functions")')
  z=z.replace('LX\nstruct Band','HX\nstruct Band')
 if flags&16:
  z=one(z,'    gain+=min(ceiling,weightR*opt);','    gain+=min(ceiling,weightR*opt);')
  z=simple(fastarc(z))
 return z
def rapid(z=None):
 return hot(z,1)
if __name__=='__main__':
 from concurrent.futures import ThreadPoolExecutor
 def f(q):build('hot'+q,trial(hot(flags=int(q))))
 with ThreadPoolExecutor(4) as pool:list(pool.map(f,sys.argv[1:]))
