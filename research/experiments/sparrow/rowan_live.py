"""Change only the order of admissible negative-score child steps.
On an actual completion, keep the original draw, unreduced bill and
window requirements. Check all learned features against replay data."""
from loon import *
def coefs(temp=False):
 if temp:return [[.01 if j in [4,5,6,10,12,13,16,17,28,31,34] else 0. for j in range(38)]for k in range(12)]
 points={}
 for l in (d/'rowan.dat').read_text().splitlines():
  if not l.startswith('fit '):continue
  a,i=map(int,l.split()[1:3])
  if i>=12:continue
  row=[0.]*38
  for k,z0 in re.findall(r'(\d+)=([.e0-9+\-]+)',l):row[int(k)]=float(z0)
  assert not any(row[k] for k in [0,1,2,3,8,36,37])
  points[a,i]=row
 assert len(points)==24
 return [[.5*(x+y)for x,y in zip(points[0,k],points[1,k])]for k in range(12)]
def rank_line(q):
 return ','.join(format(x,'.7g')for x in q)
def blend(z,temp=False,fixed=None,degree='.66',timing='true'):
 C=coefs(temp)
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 pred='''double u0=max({x0,y0,z0}),u1=min({x0,y0,z0}),u2=x0+y0+z0-u0-u1;
    int tail=x0==u0?A0:y0==u0?B0:C0,head=x0==u0?b1:y0==u0?c1:a1;
    double q=clamp(raw/scal,-2.,0.);
    '''
 # Optional feature blocks are disjoint. Specialize away any block
 # with no coefficients in the selected release.
 terms=[
   ({4:'q',5:'u0',6:'u2',7:'u1',10:'clamp(q+.82*u0,-.38,.38)',11:'clamp(u0-.72,-.32,.32)',12:'double(fail)',28:'clamp(q+u0,-.18,.18)'},''),
   ({13:'double(hit)',16:'double(t<0)',17:'double(min(C-L,D-C)==1)',31:'double(tail==a0||head==b0)',34:'clamp(q,-.16,0.)'},'''unsigned id=memo.mark(s,h);auto&prev=memo.saved[id>>16];
    bool hit=prev.when&&prev.key==id&&tide.at-prev.when<4800&&val<=prev.room+.024*scal;'''),
   ({9:'prior',14:'clamp(pressure*p/scal,-1.,1.)',15:'clamp(h.dC*price*INV_B/scal,-1.,1.)',18:'min(1.,min(C-L,D-C)*.1)',19:'double(D-L)/N',26:'double(w.total+p==0)',27:'double(g==C)',29:'clamp(q+u0+u2,-.55,.55)',30:'clamp(bonus/scal,-.7,.7)',32:'double(A0==N||c1==N)',33:'double(u2>.51)',35:'double(tail<N&&head<N&&weight[tail][head]<-1.e6)'},'''double prior=(weak(A0,a1)+weak(B0,b1)+weak(C0,c1)+low)/scal;'''),
   ({20:'hist/16.',21:'bad/16.',22:'seen/16.',23:'ever/16.',24:'double(hist>bad)',25:'double(bad>0)'},'''double hist=0,bad=0,seen=0,ever=0;
    for(int r=0;r<recent.count;r++){
     auto check=[&](int x,int y){return x<N&&recent.next[x][r]==(y==N?-1:y);};
     int sx=check(A0,b1),sy=check(B0,c1),sz=check(C0,a1);
     hist+=sx+sy+sz;bad+=check(tail,head);
     seen+=check(A0,a1)+check(B0,b1)+check(C0,c1);ever+=int(sx+sy+sz>=2);
    }''')]
 if fixed is None:
  sub('static bool retried;','''struct Rowan{
 static constexpr double tab[12][38]={'''+','.join('{'+rank_line(x)+'}'for x in C)+'''};
 int mask=0,model=0;
 long long offers=0,steps=0;
 double frac=0,blend=0;
 void init(){
  mask=atoi(envs("MODE","0"));model=(mask&15)-1;
  blend=mask&16?.53:mask&32?.22:1.;
  if(mask&1024)blend*=-1.;
  if(mask&2048)blend=0;
 }
 bool use(int depth)const{
  if(!depth||model<0||model>=12)return false;
  if((mask&64)&&depth==prevDepth)return false;
  if((mask&128)&&depth!=prevDepth)return false;
  if((mask&256)&&frac<.55)return false;
  if((mask&512)&&frac>=.55)return false;
  return true;
 }
} compass0;
static bool retried;''')
  sub(' const double curve=0.11,',' compass0.init();\n const double curve=0.11,')
  sub('fraction=frac;', 'fraction=frac;compass0.frac=frac;')
  sub('purse.reset();closeWindows();', r'''fprintf(stderr,"rowanLive %d %ld %ld %lld %lld\n",compass0.mask,iters,accepted,compass0.steps,compass0.offers);purse.reset();closeWindows();''')
  cond='compass0.use(depth)'
  degree='compass0.blend'
  pred+='int model0=compass0.model;const double* coef=compass0.tab[model0];++compass0.offers;\n    '
 else:
  cond='depth&&('+timing+')'
  assert 0<=fixed<12 and all(not a or any(i in t for t,_ in terms)for i,a in enumerate(C[fixed]))
 pred+='double key=0;\n'
 for i,(t,decl)in enumerate(terms):
  if fixed is not None and not any(C[fixed][k] for k in t):continue
  start=['','if(model0>=3)','if(model0>=3&&model0<9)','if(model0>=6&&model0<9)'][i] if fixed is None else ''
  def coef(j):return 'coef['+str(j)+']' if fixed is None else '('+format(C[fixed][j],'.7g')+')'
  expr='+'.join(coef(j)+'*('+v+')'for j,v in t.items() if fixed is None or C[fixed][j])
  pred+='    '+start+'{'+decl+'\n     key+='+expr+';\n    }\n'
 sub('  double best=depth?-extension:0.,remain=0;', '''  const bool trained='''+cond+''';
  '''+('if(trained)++compass0.steps;' if fixed is None else '')+'''
  double best=trained?-1.e40:depth?-extension:0.,remain=0;''')
 sub('    if(gain<=(branch?second:best))continue;', '    if(gain<=(trained?-extension:(branch?second:best)))continue;')
 sub('    if(tick-dead[x][y]<timeoutR)gain-=caution*scal;', '''    bool fail=tick-dead[x][y]<timeoutR;
    if(fail)gain-=caution*scal;
    if(trained){
     if(gain<=-extension)continue;
     int A0=L?s.p[L-1]:N,B0=s.p[C-1],C0=s.p[D-1],a1=s.p[L],b1=s.p[C],c1=D==N?N:s.p[D];
     double x0=weak(A0,b1)/scal,y0=weak(B0,c1)/scal,z0=weak(C0,a1)/scal,raw=val-pressure*p;
     '''+pred+'''
     gain+='''+degree+'''*(key*scal-gain);
    }''')
 sub('    bound=max(bound,(branch?second:best)-ceiling);', '    if(!trained)bound=max(bound,(branch?second:best)-ceiling);')
 return z
if __name__=='__main__':
 z=blend(dunlin(),'test'in sys.argv)
 assert z.count('{')==z.count('}')
 if 'test'in sys.argv:
  for j in [1,4,8,10]:print(j,len(blend(dunlin(),True,j)))
 else:(b/'rowan_live.cpp').write_text(z)
