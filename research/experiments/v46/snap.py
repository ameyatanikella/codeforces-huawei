from fragments import *
def both(s):
 s=fragments(s)
 s=sub(s,'   int nr=min(slots46[k],cap46);','   int nr=gen46?min(slots46[k],cap46):0;')
 s=sub(s,'    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));',r'''    if(net.n){
     State v=cur;double a=cur.F(),delta=elapsed();
     net.solve(cur,tm+.95);double t=elapsed();
     net.gen46=1;net.solve(v,tm+1.35);
     fprintf(stderr,"graph %.10g %.10g %.10g %.10g %.10g\n",cur.F()-a,v.F()-a,t-delta,elapsed()-t,v.F()-cur.F());
     cur=BEST;
    }''')
 return s
if __name__=='__main__':write('snap',counts(both(base())))
