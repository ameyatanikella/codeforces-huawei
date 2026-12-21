inject('static bool chainStep(','''
// Limited discrepancy search. Keep a second distinct continuation near
// the greedy one. A single shared budget limits the entire search tree.
static int forks,spare,banTime,failed[505][505];
static double fraction0,share0,cutRate,expand0;
''')
change('double best=depth?-extension:0.,remain=0;', '''double best=depth?-extension:0.,remain=0;
  bool split=depth&&spare>0;
  double second=split?best:1e6,other=0;
  Move alt;''')
change('if(gain<=best)continue;\n    int x=s.p[L]', '''if(gain<=(split?second:best))continue;
    int x=s.p[L]''')
change('if(gain<=best||!precedenceBlock(s,h))continue;', '''if(gain<=(split?second:best)||!precedenceBlock(s,h))continue;
    if(split){
     if(h.a==more.a&&h.b==more.b&&h.c==more.c)continue;
     if(gain<=best){second=gain;other=val;alt=h;continue;}
     second=best;alt=more;other=remain;
    }''')
change('bound=max(bound,best-ceiling);', 'bound=max(bound,(split?second:best)-ceiling);')
change('   dead[arg1][arg2]=tick;', '''   dead[arg1][arg2]=tick;
   if(spare>0&&alt.b&&second+share0*scal>=best){
    --spare;
    if(chainStep(s,w,alt,other,price,pressure,depth-1))return true;
   }''')
change('int v=w.delta(s,m,old,no);','''int v=w.delta(s,m,old,[&](int v){
  return room-pressure*v<-.50*scal-1.5*extension;
 });''')
change('const double lose=2.52;', '''const double lose=2.52;
 forks=atoi(envs("FORKS","2"));share0=atof(envs("SHARE",".26"));
 cutRate=atof(envs("CUT",".85"));banTime=atoi(envs("BAN","3"));
 fraction0=atof(envs("WHEN",".54"));expand0=atof(envs("EXPAND","1."));''')
change('if(d+grant>bump&&precedenceBlock(s,m)){','''if(d+grant*cutRate>bump&&precedenceBlock(s,m)){
     int x=s.p[m.a],y=s.p[m.c];
     if(tick-failed[x][y]<banTime&&((rng.s>>23)&7))return;
     spare=fraction>=fraction0?forks:0;
     if(spare)extension*=expand0;''')
change('++accepted;if(!win.total)offerBest(s);\n     }','++accepted;if(!win.total)offerBest(s);\n     }else failed[x][y]=tick;')
