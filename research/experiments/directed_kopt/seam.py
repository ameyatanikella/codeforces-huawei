from common import *
from replaylink import data
def build(parent=None):
 z=base() if parent is None else parent
 a='static bool chainStep(State&'
 assert z.count(a)==1
 z=z.replace(a,source('alpha')+source('seam')+a)
 a='   int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);'
 assert z.count(a)==1
 z=z.replace(a,'''   int left=gap,right=gap;
   if(t>=0&&seams.plan)seams.gaps(s,i,j,left,right,gap);
   int k0=i>j?max(a+1,b-left):max(0,a-left),k1=i>j?min(b-1,a+right):min(N,b+right);''')
 z=z.replace('for(int side=0;side<(t<0?1:2);side++){','for(int side=0;side<(t<0?1:2);side++){')
 z=z.replace('if(mainPass){\n  recent.count=', 'if(mainPass){\n  seams.plan=atoi(envs("STUDY","0"));\n  recent.count=')
 z=z.replace('if((iters&8191)==0)updateCoalitions(s,rng);','''if((iters&8191)==0)updateCoalitions(s,rng);
    if(soft&&!(iters&(seams.plan&1024?4095:16383)))seams.refresh(s);''')
 z=z.replace('purse.reset();closeWindows();',r'''fprintf(stderr,"seam %ld %.7f %lld %lld %lld\n",iters,seams.spent,seams.steps,seams.samples,seams.lens);
 purse.reset();closeWindows();''')
 assert 'seams.refresh('in z and 'seams.plan=atoi'in z
 return z
def analyse(tag,ns):
 d=read([tag])
 for t in ns:
  a=[list(map(float,next(x for x in (g/u/(c+'_'+t+'.log')).read_text().splitlines()if x.startswith('seam ')).split()[1:]))for u,c in d]
  v=list(map(st.mean,zip(*a)))
  print(t,'Msteps %.2f ms %.1f Kpairs %.0f long %.1f avg %.2f'%(v[0]/1e6,v[1]*1000,v[2]/1e3,50*v[3]/max(1,v[2]),.5*v[4]/max(1,v[2])),flush=True)
if __name__=='__main__':
 n='lkseam'
 write(n,build());cc(n)
 ns=[n+':'+str(v)for v in [0,1,2,4,8,16,32,64,68,72,128,256,512,1024]]
 trial('lkseams','four',0,ns+['judge403035776'],2.55,94631)
 analyse('lkseams',ns);report(['lkseams'])
