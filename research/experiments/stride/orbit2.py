exec((Path(__file__).parent/'orbit.py').read_text())
change('int prev[505];','int prev[505],goal[505];')
change('double begin=atof(envs("BEGIN",".0"));','''double begin=atof(envs("BEGIN",".35"));
 double attraction=atof(envs("LINK","0")),exchange=atof(envs("EXC","0")),biasT=atof(envs("BIAS","0")),boost=atof(envs("BOOST",".0"));
 double at=-1.,weight=0.;
 int*mate=nullptr;''')
change('long quantum=131072;','long quantum=65536;')
change('double split=atof(envs("SPLIT",".6")),join=atof(envs("JOIN",".68"));','double split=atof(envs("SPLIT",".8")),join=atof(envs("JOIN",".75"));')
change('if(frac>=split){','''if(frac>=split){
       mate=nullptr;''')
change('auto&a=runners[active];','''auto&a=runners[active];
      if(!done){
       auto&b=runners[1-active];
       mate=b.best>-1e19?b.goal:nullptr;
       if(mate&&exchange>0&&b.best>a.best+exchange*scal&&frac>at+.08){
        a=b;at=frac;mate=nullptr;
       }
      }''')
change('if(!done&&group&&frac>=join-.13&&!(iters&1023)){','if(!done&&group&&!(iters&1023)){')
change('x.best=max(x.best,s.F()-pressure*win.total);','''double merit=s.F()-pressure*win.total;
     if(merit>x.best){
      x.best=merit;for(int i=0;i<N;i++)x.goal[s.p[i]]=s.at(i+1);
     }''')
change('invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(group&&!done){
    invT*=1+((active==0?1:-1)*biasT);
    weight=attraction*min(1.,.05+2*(frac-begin))/(invT*2.);
   }''')
change('double d=deltaF(s,m,1,price);\n  if(soft){','''double d=deltaF(s,m,1,price);
  if(mate&&!m.type){
   auto link=[&](int i,int j){
    return i&&mate[s.p[i-1]]==s.at(j);
   };
   int a=m.a,b=m.b,c=m.c+1;
   d+=weight*(link(a,b)+link(b,c)+link(c,a)-link(a,a)-link(b,b)-link(c,c));
  }
  if(soft){''')
change('double cutoff=N>=80?atof(envs("CUT",".88")):.82;', '''int mobility=0;
   for(int i=0;i<N;++i)mobility+=hi[i]-lo[i];
   double cutoff=N>=150&&mobility>.22*N*N&&M<3*N?atof(envs("CUT",".914")):.82;''')
