"""Eight groups of three structurally related solvers. Estimate how much
a rule would gain from choosing among the three and quantify ambiguity
by exact permutations within each group. The fitted quantities are all
descriptive and do not define a rule for an individual case."""
from predict import *
from itertools import permutations,product
def triples(x):
 assert len(x)==24
 return [x[i:i+3]for i in range(0,24,3)]
def center(x):
 return [t-st.mean(r) for r in triples(x) for t in r]
def pieces(F,obs):
 # Enumerate each half separately. The six possible permutations map
 # the local scores to the three displayed totals in the same group.
 u=[unit(center(f))for f in F]
 g=triples(unit(center(obs)))
 a=[[[sum(x*t for x,t in zip(z[3*j:3*j+3],p))for z in u]for p in permutations(h)]for j,h in enumerate(g)]
 def partial(L):
  return [tuple(map(sum,zip(*pick)))for pick in product(*L)]
 return partial(a[:4]),partial(a[4:])
def nulltest(F,obs):
 u,v=pieces(F,obs)
 n=len(u)*len(v)
 targets=[abs(a+b)-1.e-12 for a,b in zip(u[0],v[0])]
 assert all(abs(t-abs(corr(center(f),center(obs))))<1.e-9 for t,f in zip(targets,F))
 t0,t1,t2,t3,t4=targets
 s0=s1=s2=s3=s4=h0=h1=h2=h3=h4=0
 for a,b,c,g,e in u:
  for i,j,k,l,m in v:
   p,q,r,s,t=abs(a+i),abs(b+j),abs(c+k),abs(g+l),abs(e+m)
   peak=max(p,q,r,s,t)
   s0+=p>=t0;s1+=q>=t1;s2+=r>=t2;s3+=s>=t3;s4+=t>=t4
   h0+=peak>=t0;h1+=peak>=t1;h2+=peak>=t2;h3+=peak>=t3;h4+=peak>=t4
 return [(j/n,k/n)for j,k in zip((s0,s1,s2,s3,s4),(h0,h1,h2,h3,h4))]
def study(tags,start=51):
 order=order0();keys=list(order)[start:start+24];assert len(keys)==24
 y=[order[k]for k in keys];target=triples(y)
 merged={(t,c):m for t in tags for c,m in panel(t,keys).items()}
 assert len(merged)==25*len(tags) and all(set(r)==set(keys)for r in merged.values())
 x=raw(merged,keys)
 names=['score','rank','lower bill','lower risk','quality']
 print(keys[0],'through',keys[-1],len(merged),'local cases',6**8,'within-triple assignments')
 tests=nulltest([x[k]for k in names],y)
 print('metric         all r   between  within    p   max-p  pairs  wins    lift     SE')
 for name,(p,mx)in zip(names,tests):
  v=x[name];vv=triples(v)
  w,h=map(sum,zip(*(concord(i,j)for i,j in zip(vv,target))))
  win=0;delta=[]
  for i,j in zip(vv,target):
   pick=[b for a,b in zip(i,j)if a==max(i)]
   win+=sum(v0==max(j)for v0 in pick)/len(pick)
   delta.append(st.mean(pick)-st.mean(j))
  print('%-12s %+.3f %+.3f  %+.3f  %.3f %.3f %2d/%2d %4.1f/8 %+.4f %.4f'%(name,corr(v,y),corr(list(map(st.mean,vv)),list(map(st.mean,target))),corr(center(v),center(y)),p,mx,w,h,win,st.mean(delta),st.stdev(delta)/8**.5))
 print('perfect in hindsight',round(st.mean(max(a)-st.mean(a)for a in target),4))
 for j,row in enumerate(triples(keys)):
  print(' '.join('%s %.3f'%(k,order[k])for k in row),'|',' '.join(max(row,key=lambda k:x[metric][keys.index(k)])for metric in names))
if __name__=='__main__':study(sys.argv[2:],int(sys.argv[1]))
