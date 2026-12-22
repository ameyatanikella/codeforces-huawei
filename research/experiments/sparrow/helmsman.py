from workshop import *
def fit(h,arm=2):
 rows=[]
 for line in (d/'bearing_fit.txt').read_text().splitlines():
  a=line.split()
  if a[0]=='direction' and a[2:5]==[str(arm),str(h),'14']:rows.append(list(map(float,a[5:])))
 assert len(rows)==2
 return [round(.5*(x+y),5)for x,y in zip(*rows)]
def make(z,m=None):
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 live=m is None
 vals=[fit(h)for h in range(3)]
 head='''struct Rudder{
 CONFIG
 double f=0;
 DIAG
} rudder;
'''
 if live:
  head=head.replace('CONFIG','int mode=0;').replace('DIAG','ll decisions=0,flips=0;')
  sub(' propagateWindows();',' propagateWindows();rudder.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' fprintf(stderr,"helm %ld %ld %lld %lld\\n",iters,accepted,rudder.decisions,rudder.flips);
 purse.reset();closeWindows();''')
 else:head=head.replace('CONFIG',f'static constexpr int mode={m};').replace('DIAG','')
 sub('static double rent;',head+'\nstatic double rent;')
 sub('double frac=(t-start)*invDur;fraction=frac;', 'double frac=(t-start)*invDur;fraction=frac;rudder.f=frac;')
 key='  int k=count++;\n  while(k&&key[k-1]<value){'
 code='''  int mm=rudder.mode;
  if((mm&3)&&rudder.f>=(mm&4?.32:.035)&&rudder.f<(mm&8?.65:.98)){
   constexpr double G[3][14]={ROWS};
   auto beta=G[(mm&3)-1];
   int l0=lo[u],h0=hi[u],l1=lo[v],h1=hi[v];
   for(int e:pred[u])l0=max(l0,s.pos[e]+1);
   for(int e:succ[u])h0=min(h0,s.pos[e]-1);
   for(int e:pred[v])l1=max(l1,s.pos[e]+1);
   for(int e:succ[v])h1=min(h1,s.pos[e]-1);
   int a0=j-(i<j),a1=i+(i<j);
   int g0=max({0,l0-a0,a0-h0}),g1=max({0,l1-a1,a1-h1});
   double c0=clamp(pu,-.6,2.),c1=clamp(pv,-.6,2.);
   int y=s.at(i+1);
   double t0=p<0?0.:(forgone-bid[v])*r;
   double t1=y<0?0.:(sv(u,y)*s.invQG-.002*rv(u,y)-res[u]-bid[y])*r;
   int d0=clamp(int(pred[u].size()),0,4)-clamp(int(succ[v].size()),0,4);
   int d1=clamp(int(succ[u].size()),0,4)-clamp(int(pred[v].size()),0,4);
   double z0=beta[0]+beta[1]*(penV<=penU?1:-1)+beta[2]*(c0-c1)
    +beta[3]*(min(1.,du*.2)-min(1.,dv*.2))+beta[4]*((!g0)-(!g1))
    +beta[5]*(min(1.,.2*g0)-min(1.,.2*g1))
    +beta[6]*(clamp(c0+.1*g0,-1.,3.)-clamp(c1+.1*g1,-1.,3.))
    +beta[7]*((g0>8)-(g1>8))+beta[8]*(min(5,coalBwd[u])-min(5,coalFwd[v]))
    +beta[9]*(t0-t1)+beta[10]*d0+beta[11]*d1+beta[12]*(i>j)
    +beta[13]*(min(c0+.1*du,3.)-min(c1+.1*dv,3.));
   if(mm&16)z0=-z0;
   bool change=abs(z0)>(mm&32?.32:mm&64?.14:.0);
   DIAG
   if(change)entry=((z0>0?2:1)<<16)|v;
  }
'''
 code=code.replace('DIAG','++rudder.decisions;rudder.flips+=change&&((z0>0)!=(penV<=penU));'if live else '')
 code=code.replace('ROWS',','.join('{'+','.join(map(str,v))+'}'for v in vals))
 sub(key,code+key)
 return z
if __name__=='__main__':save('helmsman',safe(make(dunlin())))
