import sys,subprocess as sp
# mkj.py NAME k=v ... : judge timing build of the beam stage only, real clock, prints stage lines
name=sys.argv[1];s=open('bk.cpp').read().replace('#define EV(n,d) n=ev(#n,d)\n','')
import re
for a in sys.argv[2:]:
    k,v=a.split('=');s,n=re.subn(r'EV\(%s,[^)]*\)'%k,f'{k}={v}',s);assert n==1,k
s=re.sub(r'EV\((\w+),([^)]*)\)',r'\1=\2',s).replace('#define n=ev(#n,d)','').replace('#define EV(n,d) n=ev(#n,d)\n','').replace('static double ev(const char*k,double d){const char*x=getenv(k);return x?atof(x):d;}\n','')
s=s.replace('static bool DBG=getenv("DBG");','static bool DBG=true;').replace('fprintf(stderr,','printf(').replace('elapsed()>stop)break;','elapsed()>stop)break;')
a=s.index('   int mobility=0;');b=s.index('   if(N>=50&&!BEST.p.empty()){\n    double tm=elapsed();')
s=s[:a]+s[b:]
s=s.replace('if(net.n)net.solve(cur,min(TL*.985,tm+TL*0.05));','')
open('t_'+name+'.cpp','w').write(s)
sp.run(['python3','-I','fixed.py','t_'+name+'.cpp','u_'+name+'.cpp','.0004','judge'],check=True)
s=open('u_'+name+'.cpp').read()
i=s.index('if(N>=12&&!build(');j=s.index(';}}',i) if ';}}' in s[i:i+400] else s.index('if(a.cost<cur.cost)cur=a;}',i)+len('if(a.cost<cur.cost)cur=a;}')
s=s[:i]+'build(cur,TL*(gdK()>=BK?SF:.5));'+s[j:]
open('u_'+name+'.cpp','w').write(s.replace('return FT+=.0004;','return wallT();').replace('static double FT=0;static double elapsed(){return wallT();}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}','static double FT=0;static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}static double elapsed(){return wallT();}'))
print(sp.run(['python3','pack.py','u_'+name+'.cpp','j_'+name],capture_output=True,text=True))
