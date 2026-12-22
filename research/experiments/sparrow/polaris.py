"""Choose a next connection by forecasting its progress at a future date.
Weights come from the other agents in the same randomized shortlist."""
from workshop import *
def models():
 x={}
 for row in (d/'tangent_cap.txt').read_text().splitlines():
  r=row.split()
  if r[0]=='beta':k=tuple(map(int,r[1:4]));a=list(map(float,r[4:]))
  elif r[0]=='armcoef':k=(int(r[1]),5+int(r[2]),12);a=list(map(float,r[3:]))
  else:continue
  assert len(a)==36;x[k]=a
 p=[]
 for h,j in [(0,1),(2,1),(3,1),(0,8),(2,8),(3,8),(2,12),(2,22),(2,36),(0,36),(3,36),(5,12),(6,12)]:
  p.append([(u+v)*.5 for u,v in zip(x[0,h,j],x[1,h,j])])
 return p
def cppnum(f):
 return ('%.5f'%f).rstrip('0').rstrip('.')or '0'
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 p=models()
 cfg='int mode=0;'if live else f'static constexpr int mode={m};'
 head='''// Score a uniformly requested transition by its propensity to
// participate in progress lasting beyond the next set of moves.
struct CompassPool{
 '''+cfg+'''
 double phase=0;
 int current=0;
 double pred[505][24];
 int neighbor[505][24],degree[505];
 double tilt()const{return mode&16?.40:mode&32?1.:mode&64?1.45:.76;}
 bool on()const{return mode&&phase>=(mode&1024?.37:.035)&&phase<=(mode&2048?.68:.98);}
 METRICS
} polar;
'''
 if live:
  head=head.replace('METRICS','ll rows=0,changed=0,checks=0;double size=0;')
  sub(' propagateWindows();',' propagateWindows();polar.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' fprintf(stderr,"polar %ld %ld %lld %lld %lld %.7f\\n",iters,accepted,polar.rows,polar.changed,polar.checks,polar.size);
 purse.reset();closeWindows();''')
 else:head=head.replace('METRICS','')
 sub('static double rent;',head+'\nstatic double rent;')
 sub('double frac=(t-start)*invDur;fraction=frac;', 'double frac=(t-start)*invDur;fraction=frac;polar.phase=frac;')
 sub('static void rerank(const State&s,int u){','''static void rerank(const State&s,int u){
 auto &pr=polar;int policy=pr.mode,model=policy&15;
 double raw[24],score0[24];int order0[24];''')
 features=(d/'tangent.features').read_text()
 features=features.replace("    value,double","    clamp(value,-14.,14.),double").replace("),z,reg,max(0.,reg)", "),z,clamp(reg,-5.,5.),clamp(reg,0.,5.)").replace("(forgone-bid[v])*r","clamp((forgone-bid[v])*r,-5.,5.)").replace("sqrt(rep),keep,", "sqrt(rep),clamp(keep,-5.,5.),")
 values=features.split('double tangentInput[]={')[1].split('};')[0]
 simple=features[:features.index('  double tangentInput[]')]
 # Use a compact model in the hot lookup. The other fits are controls.
 if live:
  eval0='''  constexpr double beta0[13][36]={'''+','.join('{'+','.join(map(cppnum,row))+'}'for row in p)+'''};
  double predicted=0;
  for(int j=0;j<36;j++)predicted+=beta0[model][j]*tangentInput[j];'''
 else:
  pieces=[];prev=depth=0
  for i,c in enumerate(values+','):
   depth+=int(c=='(')-int(c==')')
   if c==','and not depth:
    pieces.append(values[prev:i]);prev=i+1
  # Use the explicit expressions for actual release models.
  assert len(pieces)==36,len(pieces)
  w=p[m&15]
  eval0='  double predicted='+'+'.join(cppnum(w[i])+'*('+e.strip()+')'for i,e in enumerate(pieces)if abs(w[i])>=1e-5)+';'
  features=simple
 target='''
  double pg=value;
  if(pr.on()){
'''+features+eval0+'''
   double oldlog=clamp(value,-14.,14.)*BASELOG;
   pg=oldlog+pr.tilt()*(predicted-oldlog);
   if(policy&4096)pg-=.75*(rep>.2);
   if((policy&128)==0)value=pg;
  }
  int k=count++;
  while(k&&key[k-1]<value){'''
 target=target.replace('BASELOG',cppnum(p[1][0]))
 sub('  int k=count++;\n  while(k&&key[k-1]<value){',target)
 sub('   key[k]=key[k-1];\n   row[k]=row[k-1];', '''   key[k]=key[k-1];score0[k]=score0[k-1];
   row[k]=row[k-1];''')
 sub('  key[k]=value;\n  row[k]=entry;\n }\n}', '''  key[k]=value;score0[k]=pg;
  row[k]=entry;
 }
 pr.degree[u]=0;
 if(pr.on()&&(policy&(128|256|512))&&count){
  pr.degree[u]=count;
  copy_n(score0,count,pr.pred[u]);copy_n(row,count,pr.neighbor[u]);
 }
}''')
 # A soft distribution with a uniform component protects scarce alternatives.
 sub('  int h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;\n }\n}', '''  int h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;
 }
 auto &z=polar;
 int n=z.degree[u];
 if(n&&z.on()){
  int m=z.mode;
  double weights[24],sum=0,top=*max_element(z.pred[u],z.pred[u]+n);
  double k=m&256?.58:m&512?1.17:.84;
  for(int i=0;i<n;i++){
   double h=max(-15.,k*(z.pred[u][i]-top));
   sum+=weights[i]=exp(h);
  }
  double t=0;int a=0;
  REPORT
  for(int i=0;i<n;i++){
   t+=.88*weights[i]/sum+.12/n;
   while(a<32&&(a+.5<32*t||i+1==n)){
    SEE
    tableQ[u][a++]=z.neighbor[u][i];
   }
  }
 }
}'''.replace('REPORT','++z.rows;z.size+=sum;'if live else '').replace('SEE','z.changed+=tableQ[u][a]!=z.neighbor[u][i];if((z.mode&16384)&&((z.neighbor[u][i]&65535)>=N||u==(z.neighbor[u][i]&65535)))abort();++z.checks;'if live else ''))
 sub('static void initQ(unsigned sh){','static void initQ(unsigned sh){fill_n(polar.degree,N,0);')
 z=z.replace(' double raw[24],score0[24];int order0[24];',' double score0[24];')
 return z
if __name__=='__main__':save('polaris',safe(make(dunlin())))
