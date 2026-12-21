from fragments import *
def epochs(s):
 s=fragments(s).replace('cap46=2048','cap46=256')
 s=sub(s,' int amount46=', ''' int steps46=atoi(envs("COUNT","9")),range46=atoi(envs("RANGE46","336"));
 double first46=atof(envs("FIRST",".48")),last46=atof(envs("FINAL",".97"));
 int amount46=''')
 s=sub(s,' double nextMerge=.625;',' double nextMerge=net.first46;')
 s=sub(s,'    nextMerge+=.085;','    nextMerge+=(.975-net.first46)/net.steps46;')
 s=sub(s,'    net.solve(b,deadline,max(0,net.n-960));','''    net.solve(b,deadline,max(0,net.n-net.range46));
    fill_n(net.slots46,N,0);''')
 s=sub(s,'    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));','''    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05),int(net.n*(1.-net.last46)));''')
 return s
if __name__=='__main__':write('epochs',counts(epochs(base())))
