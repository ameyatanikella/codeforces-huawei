"""Predict the price of a new predecessor using live token sums and both movable endpoints.
Dunlin periodically reranks each outgoing list. Its incoming list can be static for much longer."""
from lab import *
def build(z,m=None):
 trial=m is None
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,a
  z=z.replace(a,b)
 text='''struct Intake{
 MODE
 void update(const State&s,int v){
  if(!mode||nr[v]<2)return;
  int j=s.pos[v],num=nr[v];
  double key[12];
  auto&row=invQ[v];
  double k=1./scal;
  int protectedN=mode&16?2:mode&8?1:0;
  int first=mode&32?0:protectedN;
  CHECK1
  for(int t=first;t<num;t++){
   int u=row[t],i=s.pos[u]+1;
   int h=s.at(i),d=abs(i-j);
   ll o=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
   auto penalty=[&](int x,ll cost,int pos){
    double r=clamp(double(cost)*INV_B*k,-.7,2.);
    return r+.18*min(9,WindowPenalty::distance(x,pos));
   };
   double a=penalty(u,o*PIN[u]-p*O[u],j-(i<j));
   double b=penalty(v,p*O[v]-o*PIN[v],i-(i>j));
   double q=k*(weight[u][v]-alpha*res[u]);
   double loss=h<0?0:k*(sv(u,h)*s.invQG-.002*rv(u,h)-bid[h]-res[u]);
   double adjust=(mode&1?.61:0)*min(a,b)+(mode&2?.14:0)*(a+b);
   adjust+=(mode&4?.43:0)*loss+(mode&64?.37:0)*trust[u]/16.;
   adjust+=(mode&128?.32:0)*min(2.,d/60.)+(mode&256?.55:0)*(d==0);
   if(mode&512)adjust*=.43;
   double val=q-adjust;
   int r=t;
   while(r>first&&key[r-1]<val)key[r]=key[r-1],row[r]=row[r-1],--r;
   key[r]=val;row[r]=u;
  }
  CHECK2
 }
} intake;
'''
 if trial:
  text=text.replace('MODE','int mode=0; long long updates=0,top=0,changed=0,closed=0,inc=0;')
  text=text.replace('CHECK1','''int back[12];copy_n(row,num,back);''').replace('CHECK2','''++updates;top+=(back[0]!=row[0]);
  for(int j=0;j<min(5,num);j++)changed+=find(back,back+min(5,num),row[j])==back+min(5,num);
  if(mode&32768){
   sort(back,back+num);
   int copy[12];copy_n(row,num,copy);sort(copy,copy+num);
   if(memcmp(back,copy,sizeof(int)*num))abort();
   for(int k=1;k<num;k++)if(copy[k]<=copy[k-1])abort();
  }''')
  sub(' propagateWindows();',' propagateWindows();intake.mode=atoi(envs("STUDY","0"));')
  sub('purse.reset();closeWindows();','''auto&p=intake;
 fprintf(stderr,"intake %ld %ld %lld %lld %lld %lld %lld\\n",iters,accepted,p.updates,p.top,p.changed,p.closed,p.inc);
 purse.reset();closeWindows();''')
  sub('    reply.write(reply.record(s,h,g));','    ++intake.closed;intake.inc+=t>=0&&z>=limit;reply.write(reply.record(s,h,g));')
 else:
  text=text.replace('MODE',f'static constexpr int mode={m};').replace('CHECK1','').replace('CHECK2','')
 sub('static int nextK,stepK;',text+'static int nextK,stepK;')
 a='     rerank(s,u);'
 sub(a,'''     if(!(intake.mode&1024)||frac>=.34){
      intake.update(s,u);intake.update(s,(u+1)%N);
     }
'''+a)
 if trial or m&2048:
  a='   layers=frac<.44?12:12;'
  sub(a,a+'''
   if(shortlist&&(intake.mode&2048)&&!(iters&4095))
    for(int j=(iters>>12)&7;j<N;j+=8)intake.update(s,s.p[j]);''')
 return z
def stats(tag):
 data=read([tag])
 for n in sorted(next(iter(data.values()))):
  if not n.startswith('intake:'):continue
  r=[list(map(int,next(line for line in (g/k/(c+'_'+n+'.log')).read_text().splitlines()if line.startswith('intake ')).split()[1:]))for k,c in data]
  it,ac,u,t,c,x,y=map(sum,zip(*r))
  print(n,'M iters %.1f accepted %.1fK top%% %.2f added %.3f incoming%% %.2f'%(it/1e6,ac/1e3,100*t/max(1,u),c/max(1,u),100*y/x))
if __name__=='__main__':
 new('intake',build(base()));compile_all('intake')
 trial('intakeProof','two',1,['intake:'+str(32768+i)for i in [7,2075,15,272,511]],.66,177821,[1,3,5,6,11,14,20])
 stats('intakeProof')
 choices=[0,1,2,4,5,7,15,23,65,69,131,197,453,965,1221,2245,2501]
 trial('intake_a','one',1,['intake:'+str(v)for v in choices],2.45)
 stats('intake_a');report(['intake_a'])
