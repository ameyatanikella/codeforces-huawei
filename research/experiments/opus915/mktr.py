s=open('fin1.cpp').read()
def R(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a);s=s.replace(a,b)
R('   double frac=(t-start)*invDur;fraction=frac;','   double frac=(t-start)*invDur;fraction=frac;{static double tn=.05,ac=0;static int cn=0;ac+=100*(Qsum+s.G)/U*exp(-s.cost*INV_B-.002*s.E)-win.total*0;cn++;if(frac>=tn){fprintf(stderr,"%.4f ",ac/cn);ac=cn=0;tn+=.05;}}')
R(' RNG rng(32769009469546ULL);',' RNG rng(strtoull(getenv("ROUTE_RNG"),nullptr,10)*2654435761ULL+1);')
open('tr.cpp','w').write(s)
