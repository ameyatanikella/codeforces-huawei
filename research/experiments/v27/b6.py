exec(open('b5.py').read().rsplit('put("lab.cpp")',1)[0])
pre('static bool chainStep(','''static inline bool ordered(const State&s,const Move&m){
 return m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):precedenceBlock(s,m);
}''')
rep(' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};',''' int cuts[4]={m.a,m.a+m.c+1-m.b,m.c+1,0};
 if(m.type){
  cuts[1]=m.type==2?m.a+m.c+1-m.j:m.a+1;
  cuts[3]=m.type==2?m.c+1-m.b+m.a:m.c;
 }''')
rep('   if(h.a==m.a&&h.c==m.c&&h.b==cuts[1])continue;', '   if(!m.type&&h.a==m.a&&h.c==m.c&&h.b==cuts[1])continue;')
rep(' Move inv;inv.a=m.a;', ' Move inv;inv.type=m.type;inv.j=cuts[3];inv.a=m.a;')
rep('    if(m.type||fraction<pivot)return;', '    if(fraction<pivot||(m.type&&fraction<startFour))return;')
rep('     double opt=max({loss(m.a-1,m.b),loss(m.c,m.a),loss(m.b-1,m.c+1)});','''     double opt;
     if(m.type){
      int b=m.type==2?m.b:m.a+1,c=m.type==2?m.j:m.c;
      opt=max({loss(m.a-1,c),loss(c-1,m.a),loss(b-1,m.c+1),loss(m.c,b)});
     }else opt=max({loss(m.a-1,m.b),loss(m.c,m.a),loss(m.b-1,m.c+1)});''')
rep('d+grant>bump&&precedenceBlock(s,m)', 'd+grant>bump&&ordered(s,m)')
pre(' const double lose=2.4;', ' const double startFour=atof(envs("F",".42"));')
rep(' const int mode=2,width=4,bias=6;', ' const int mode=atoi(envs("M","2")),width=4,bias=6;')
put("lab.cpp")
