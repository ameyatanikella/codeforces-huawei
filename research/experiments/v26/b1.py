exec(open("base.py").read())
rep(' if(!precedenceBlock(s,m))return false;\n int v=w.delta', ' if(!(m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):precedenceBlock(s,m)))return false;\n int v=w.delta')
rep(' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};',''' int a=m.a,b=m.b,c=m.j,d=m.c+1;
 int cuts[4]={a,a+d-b,d,-1};
 if(m.type==2)cuts[1]=a+d-c,cuts[3]=a+d-b;
 if(m.type==1)cuts[1]=a+1,cuts[3]=d-1;''')
rep('for(int k:cuts)if(k&&k<N)', 'for(int k:cuts)if(k>0&&k<N)')
rep('   if(h.a==m.a&&h.c==m.c&&h.b==cuts[1])continue;', '   if(!m.type&&h.a==m.a&&h.c==m.c&&h.b==cuts[1])continue;')
rep(' Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1];inv.dC=-m.dC;inv.dGi=-m.dGi;inv.dEi=-m.dEi;', ''' Move inv=m;inv.b=cuts[1];inv.j=cuts[3];inv.dC=-m.dC;inv.dGi=-m.dGi;inv.dEi=-m.dEi;''')
pre(' const int mode=2,width=4,bias=6;', ''' const double tightX=atof(envs("W","1"));
 const int rep4=atoi(envs("R4","2"));long try4=0,ok4=0;''')
rep(' const int mode=2,width=4,bias=6;', ' const int mode=atoi(envs("M","4")),width=atoi(envs("WD","4")),bias=atoi(envs("BI","6"));')
rep(' scan=2;term=.6;',' scan=atoi(envs("SCAN","2"));term=.6;')
rep('    if(m.type||fraction<pivot)return;', '    if((m.type&&!rep4)||fraction<pivot)return;')
rep('    if(d+grant>bump){', '    if(d+grant*(m.type?tightX:1.)>bump){\n     try4+=m.type!=0;')
rep('pressure,fraction>=origin?layers:0)){\n      ++accepted;', 'pressure,fraction>=origin&&(!m.type||rep4>1)?layers:0)){\n      ok4+=m.type!=0;++accepted;')
pre(' BADN=0;\n}', ''' if(getenv("LOG"))fprintf(stderr,"%ld/%ld/%ld/%ld",ok4,try4,accepted,iters);''')
put('lab.cpp')
