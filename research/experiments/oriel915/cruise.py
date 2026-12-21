from hot import *
def bridgecost(z):
 z=one(z,'static int nextK,stepK;','static int nextK,stepK;\nstatic double branchScore;')
 z=one(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));', '''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   branchScore=.65*clamp((frac-.35)*4.,0.,1.);''')
 start=z.index('    double opt=max({weak(xi,yj')
 end=z.index('});',start)
 x,y,w=z[start+20:end].split('),weak(')
 a='weak(xi,yj,one)' if 'one' in x else 'weak(xi,yj)'
 b='weak(xj,yk,vx)' if 'vx' in y else 'weak(xj,yk)'
 c='weak(xk,yi,vy)' if 'vy' in w else 'weak(xk,yi)'
 z=rep(z,'    double opt=max({weak(xi,yj','    if(gain<=(branch?second:best))continue;',f'''    double q1={a},q2={b},q3={c};
    double opt=max({{q1,q2,q3}});
    double inc=weightR*opt;
    if(branchScore){{
     double low=min({{q1,q2,q3}});
     double mid=(q1+q2+q3)-low-opt;
     // Both exposed joins matter when choosing how to continue.
     double value=.27*opt+.25*low-.09*mid+.08*max(0.,opt-.65*scal)+.31*scal;
     inc+=branchScore*(value-inc);
    }}
    gain+=min(ceiling,inc);
''')
 return z
def cruise(z=None):return bridgecost(hot(z,31))
if __name__=='__main__':build('cruise',trial(cruise()))
