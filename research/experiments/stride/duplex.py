s=Path('research/sources/former_names/solver_prism.cpp').read_text()
orbit=Path('research/sources/former_names/solver_orbit.cpp').read_text()
a=orbit.index(' // Orbit:')
b=orbit.index('   if(soft&&dual.mode',a)
u=s.index(' for(;;iters++){')
v=s.index('   if(soft&&frac>=reflect',u)
s=s[:u]+orbit[a:b]+s[v:]
a=orbit.index('   if(group&&!done){')
b=orbit.index('  if(soft){\n   int old=win.before(m);',a)
u=s.index('  }\n  extension=recovery/invT;')
v=s.index('  if(soft){\n   int old=win.before(m);',u)
s=s[:u]+orbit[a:b]+s[v:]
change('double reflect=.45;', 'double reflect=atof(envs("FLIP",".45")),interval=atof(envs("INTERVAL",".25"));')
change('reflect+=.25;', 'reflect+=interval;')
change('constexpr double split=.80,join=.75,begin=.39,attraction=.35,exchange=4.;', '''double split=atof(envs("SPLIT",".8")),join=atof(envs("JOIN",".75")),begin=atof(envs("BEGIN",".39")),attraction=atof(envs("LINK",".35")),exchange=4.;''')
change('    mirror(s,win,shortlist);','''    mirror(s,win,shortlist);
    if(group&&!done){
     // Keep both walkers in the same coordinate system. Transpose the
     // two guest maps and the suspended walk's temperature history.
     auto links=[&](int*m){
      int p[505];fill_n(p,N,-1);
      for(int i=0;i<N;i++)if(m[i]>=0)p[m[i]]=i;
      copy_n(p,N,m);
     };
     for(auto&x:runners)if(x.best>-1e19)links(x.goal);
     auto&alt=runners[1-active];links(alt.prev);
     auto&z=alt.route;auto&w=alt.w;
     reverse(z.p.begin(),z.p.end());z.rebuild(0,N-1);
     w.init(z);
     for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
    }''')
