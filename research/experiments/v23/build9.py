from pathlib import Path
exec(Path('build6.py').read_text().split("\nPath('lab.cpp')")[0])
insert('static void anneal(',Path('bank.inc').read_text())
rep('junction[u][v]=sr(u,v);','junction[u][v]=(sr(u,v)&131071)+((sr(u,v)>>17)<<19);')
replace_section(' uint32_t w1=junction',' return true;\n}', ''' uint32_t g=junction[i][D]+junction[j][C]+junction[k][A],h=junction[i][A]+junction[j][D]+junction[k][C];
 m.dGi=int(g&524287)-int(h&524287);
 m.dEi=int(g>>19)-int(h>>19);
 m.dC=(s.PO[c]-s.PO[b])*(s.PP[b]-s.PP[a])-(s.PP[c]-s.PP[b])*(s.PO[b]-s.PO[a]);
''')
insert(' const bool adapt=', ''' const int chance=atoi(envs("CHANCE","12"));
 multiK=atoi(envs("SIZE","4"));rough=atoi(envs("TOP","0"));nShift=atoi(envs("LEN","6"));
 for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);''')
rep('  Move m;\n  if(local', '  Move m;\n  double carry=-1;\n  if(local')
rep('   if(!quick(s,rng,m))continue;', '''   if((int)(rng.s>>48&15)<chance){
    if(!fan(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;
   }else if(!quick(s,rng,m))continue;''')
rep('   double coin=rng.uni();','   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;')
rep('   if(coin>=fastAccept((d+pressure*old)*invT))continue;', '   if(d+coin+pressure*old<=0)continue;')
rep('return coin>=fastAccept((d-pressure*x)*invT);','return d+coin<=pressure*x;')
rep('if(!(d>=0)&&!(rng.uni()<fastAccept(d*invT)))continue;', 'if(d<0&&d+(carry>=0?carry:coins[rng.next()&4095]/invT)<=0)continue;')
s=s.replace('CH*.04','CH*.18').replace('envs("KEEP","1.2")','envs("KEEP","1.4")')
Path('lab.cpp').write_text(s)
