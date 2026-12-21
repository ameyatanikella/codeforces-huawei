"""Charge the classifier for the measured work of successful AND failed
repairs. The ordering is a proposal decision. None of these coefficients
replace the final objective, bill or feasibility test."""
from vireo import *
from rail import formula
def params(k):
 t=(d/('spray'+k+'.dat')).read_text().splitlines()
 values={};cut={}
 for l in t:
  if l.startswith('fit '):
   j=int(l.split()[1]);r=[0.]*49
   for x,y in re.findall(r'(\d+)=([+\-.0-9e]+)',l):r[int(x)]=float(y)
   values[j]=r
  if l.startswith('eval '):cut[int(l.split()[1])]=float(l.split()[2])
 assert len(values)==len(cut)==24
 for i,r in values.items():r[48]=cut[i]
 return [values[j]for j in range(24)]
def models():
 return [[.5*(a0+b0)for a0,b0 in zip(x,y)]for x,y in zip(params('C'),params('L'))]
fields=[
 ({j:t for j,t in formula().items()if j in [0,1,2,3,4,7,8,12,37]},''),
 ({17:'max({p0,p1,p2})'}, '''  double p0=loss(a-1,a),p1=loss(b-1,b),p2=loss(c-1,c);
'''),
 ({**{j:t for j,t in formula().items()if j in [9,14,16,40,42,45]},18:'min({p0,p1,p2})'},''),
 ({29:'min(1.,.2*ds)',30:'double(w.total!=0)',31:'min(1.,pressure*old/scal)',33:'double(!w.freeAll)',41:'clamp(h-.74,0.,1.)',43:'clamp(q+.68*h,-.2,.2)',47:'double(chronicle.active)'},'''  int old=w.before(m);
  int ds=w.distance(s.p[a],a+c-b)+w.distance(s.p[b],a);
'''),
 ({5:'clamp(dif,-2.,2.)',6:'clamp(dif+h,-1.,1.)',13:'clamp(dif+h,-.2,.2)',28:'clamp(wp,-1.,1.)'},'''  int v=w.delta(s,m,old,[](int){return false;});
  if(v==w.forbidden)return false;
  double wp=pressure*v/scal,dif=q-wp;
'''),
 ({20:'better/16.',21:'current/16.',24:'double(better>0)',25:'double(current>0)',26:'double(sup[l]>0&&sup[r]>0)'},'''  int have[3]={a?s.p[a-1]:N,s.p[b-1],s.p[c-1]},to[3]={s.p[a],s.p[b],c==N?N:s.p[c]};
  int weak=d0==h?0:d1==h?1:2,l=(weak+1)%3,r=(weak+2)%3,sup[3]={},better=0,current=0;
  for(int t=0;t<3;t++)if(have[t]!=N){
   for(int j=0;j<recent.count;j++){
    int y=recent.next[have[t]][j];
    current+=y==to[t];sup[t]+=y==to[(t+1)%3];
   }
   better+=sup[t];
  }
''')]
def spray(z,fixed=None,placeholder=False):
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 ids=set(j for tab,_ in fields for j in tab)
 if placeholder:W=[[.1 if j in ids or j==48 else 0. for j in range(49)]for i in range(24)]
 else:
  W=models()
  for k,row in enumerate(W):
   allowed=set(j for tab,_ in fields[:1+k//4]for j in tab)
   assert all(v==0. or j in allowed or j==48 for j,v in enumerate(row)),k
 p=z.index('struct Filter{');a=z.index('  double key=',p);b0=z.index('  return accept;',a)
 oldkey=z[a:b0].split('=',1)[1].split(';')[0]
 if fixed is None:
  decl='  int cls=(tune&31);const double *arr=weights[cls];\n'
  def coefficient(i):return 'arr[%d]'%i
 else:
  decl=''
  def coefficient(i):return '('+format(W[fixed][i],'.7g')+')'
 chunks=[]
 for k,(t,prep) in enumerate(fields):
  if fixed is not None and k>fixed//4:break
  expr='+'.join(coefficient(j)+'*('+v+')'for j,v in t.items()if fixed is None or W[fixed][j])
  chunks.append(prep+('  key+='if k else'  double key=')+expr+';\n')
 if fixed is None:
  txt=','.join('{'+','.join(format(v,'.8g')for v in row)+'}'for row in W)
  sub('struct Filter{','struct Filter{\n static constexpr double weights[24][49]={'+txt+'};\n int tune=0;ll trials=0,picks=0;')
  a=z.index('  double key=',p);b0=z.index('  return accept;',a)
  for j,u in enumerate(chunks):
   if j==2:decl+='   if(cls>=8){\n'
   elif j==3:decl+='    if(cls>=12){\n'
   elif j:decl+='      if(cls>='+str(j*4)+'){\n'
   decl+=u
  decl+='  }}}}}\n'
 else:decl+=''.join(chunks)
 decl+='  key-='+coefficient(48)+'+.9926;\n'
 if fixed is None:
  decl+='''  double org='''+oldkey+''';
  double mix=tune&32?.5:tune&64?frac:tune&128?1.-frac:1.;
  key=org+(key-org)*mix;
  if(tune&256)key=org;
  double amount=tune&512?.31:tune&1024?.89:.56;
  double curve=tune&2048?1.48-frac:tune&4096?.96:tune&8192?(frac<.25?1.2:frac+.36):(.45+frac);
  if(tune&16384)key+=1.25*min(1.,coin/scal);
  bool accept=key>=boundary;
  boundary=clamp(boundary+(tune&32768?.0008:.0022)*(accept-amount*curve*paid),-8.,5.);
  trials++;picks+=accept;
'''
 else:decl+=z[z.index('  bool accept=key>=boundary;',a):b0]
 z=z[:a]+decl+z[b0:]
 sub('double bump,bool paid){','double bump,bool paid,const WindowPenalty&w,double pressure){')
 sub('price,bump,d+grant>bump)', 'price,bump,d+grant>bump,win,pressure)')
 if fixed is None:
  sub(' const double curve=0.11,',' filter0.tune=atoi(envs("MODE","0"));if((filter0.tune&31)>23)abort();\n const double curve=0.11,')
  sub('purse.reset();closeWindows();','fprintf(stderr,"spray %ld %ld %lld %lld %.3f\\n",iters,accepted,filter0.trials,filter0.picks,filter0.boundary);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 if 'test'in sys.argv:
  for i in [None,0,5,11,12,16,20]:print(i,len(spray(vireo(),i,True)))
 else:(b/'spray.cpp').write_text(spray(vireo()))
