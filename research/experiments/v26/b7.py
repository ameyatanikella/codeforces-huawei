exec(open('b3.py').read().rsplit('put("lab.cpp")',1)[0])
rep(' if(depth==layers||!depth)prevDepth=depth;','')
pre('     if(chainStep(s,win,m,d+coin,price,pressure,fraction>=origin?layers:0)){','     prevDepth=fraction>=origin?layers:0;')
pre(' const int liftR=5;', ''' const double loosen=atof(envs("WID",".62")),pay=atof(envs("PAY",".35")),fine=atof(envs("FINE","0"));
 const unsigned skips=atoi(envs("SKIP","4"));''')
rep('    if(d+grant>bump){','''    if(d+grant<=bump){
     if((rng.s>>32&15)>=skips||d+grant+1.7*scal<=bump||fraction<pay)return;
     auto weak=[&](int a,int b){
      if(a<0||b<0)return 0.;
      return res[a]+bid[b]-sv(a,b)*s.invQG+.002*rv(a,b);
     };
     double refund=max({weak(s.at(m.a-1),s.p[m.b]),weak(s.p[m.c],s.p[m.a]),weak(s.p[m.b-1],s.at(m.c+1))});
     if(d+grant+loosen*refund<=bump+fine*scal)return;
    }
    {''')
s=s.replace('"WR",".62"','"WR",".76"').replace('"DP","4"','"DP","5"').replace('"STA",".42"','"STA",".62"').replace('"NK","36"','"NK","30"').replace('"SK","3"','"SK","5"').replace('"X","2.2"','"X","2.4"').replace('"Y","4"','"Y","4.5"')
put("lab.cpp")
