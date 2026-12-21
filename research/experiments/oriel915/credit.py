from swift import *
def credit(z=None):
 z=z or lean()
 z=one(z,'static int nextK,stepK;', '''static int nextK,stepK;
struct Decision{
 int mode=0;
 double keep=0,weight=0,base=0,offset=0,pick=0;
 void set(double phase,double ht){
  double active=mode&8?clamp((phase-.35)*4.,0.,1.):1.;
  weight=(mode&1)?active*keep:0.;
  base=(mode&2)?active*pick:0.;
  if(mode&4)offset=clamp(1.-(phase-.23),.4,1.3)*.21;
 }
} policy;''')
 z=rep(z,'    double opt=max({weak(xi,yj)', '    if(gain<=(branch?second:best))continue;', '''    double q1=weak(xi,yj),q2=weak(xj,yk),q3=weak(xk,yi);
    double opt=max({q1,q2,q3});
    double inc=weightR*opt;
    if(policy.weight){
     double low=min({q1,q2,q3});
     double mid=(q1+q2+q3)-low-opt;
     // The observed probability of completing a continuation depends
     // both on the exposed gap and the quality of the other two links.
     double value=.27*opt+.25*low-.09*mid+.08*max(0.,opt-.65*scal)+policy.offset*scal;
     inc+=policy.weight*(value-inc);
    }
    gain+=min(ceiling,inc);
''')
 z=one(z,'  bool accept=key>=boundary;', '''  if(policy.base){
   double n=min({d0,d1,d2}),m=min({p0,p1,p2}),r=max({p0,p1,p2});
   double j=(p0+p1+p2)-m-r;
   double fee=relief.add(s,m_)/scal;
   double c=m_.dC*price*INV_B/scal;
   double extra=clamp(q+.82*h,-2.,0.);
   double value=.58*q+.12*h+.21*min(h,.45)-.48*g+.2*n-.36*fee
                +.16*c+.9*r-.54*j+.13*m+.11*extra-.21*frac-.75;
   key+=policy.base*(value-key);
  }
  bool accept=key>=boundary;'''.replace('m=min({p0','tiny=min({p0').replace('m-r;','tiny-r;').replace('+.13*m+','+.13*tiny+').replace('m_', 'm'))
 z=one(z,' nextK=30;stepK=5;', ''' policy.mode=atoi(envs("MODE","0"));policy.keep=atof(envs("MIX",".65"));policy.pick=atof(envs("PICK",".62"));policy.offset=atof(envs("BIAS",".31"));
 nextK=30;stepK=5;''')
 z=one(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));', '''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   policy.set(frac,1./(scal*invT));''')
 return z
if __name__=='__main__':build('credit',trial(credit()))
