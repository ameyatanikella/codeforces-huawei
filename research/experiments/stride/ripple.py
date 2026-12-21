exec((Path(__file__).parent/'orbit_release.py').read_text())
change('constexpr double split=.80,join=.75,begin=.39,attraction=.35,exchange=4.;','constexpr double split=.79,join=.72,begin=.32,attraction=.56,exchange=3.;')
change('if(group&&!done){\n\n    weight=', '''if(group&&!done){
    // One branch explores while the other consolidates.
    invT*=active?.925:1.075;
    weight=''')
change('int prev[505],goal[505];','int prev[505],goal[505];')
change('double nextMerge=.625;', 'double nextMerge=.725;')
change('nextMerge+=.085;', 'nextMerge+=.108;')
change('if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));', 'if(net.n)net.solve(cur,min(TL*.96,tm+TL*0.05),max(0,net.n-(cutoff>.9?1800:3840)));')
change('const int chance=8, GRate=256;', 'const int chance=8, GRate=384;')
change('if(d+grant>bump&&precedenceBlock(s,m)){','''if(d+grant*.86>bump&&precedenceBlock(s,m)){
     static int fail[505][505];
     int x=s.p[m.a],y=s.p[m.c];
     if(tick-fail[x][y]<3&&((rng.s>>23)&7))return;''')
change('++accepted;if(!win.total)offerBest(s);\n     }','++accepted;if(!win.total)offerBest(s);\n     }else fail[x][y]=tick;')
change('int v=w.delta(s,m,old,no);','''int v=w.delta(s,m,old,[&](int z){
  return room-z*pressure<-.4*scal-1.4*extension;
 });''')
change('// Orbit:', '// Ripple:')
