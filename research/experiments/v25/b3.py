exec(open('base.py').read())
i=s.index('static int invK,invQ');j=s.index('static int nextK',i);inc=s[i:j];s=s[:i]+s[j:]
pre('static inline bool quick(',inc+'''static int hot[256],hotP,frequent,depthD,backD,reach,fastD;
static void remember(const State&s,const Move&m){
 int cuts[4]={m.a,m.a+m.c+1-m.b,m.c+1,m.j};
 if(m.type){cuts[1]=m.a+1;cuts[3]=m.c;}
 for(int i=0;i<(m.type?4:3);i++)if(cuts[i]&&cuts[i]<N){
  int u=s.p[cuts[i]-1];
  hot[hotP++&255]=u;
 }
}''')
rep(' int x=s.pos[u],e=tableQ[u][(r>>35)&31];',''' if(hotP>depthD&&int((r>>45)&15)<frequent)u=hot[(hotP-1-int(((r>>24&65535)*depthD)>>16))&255];
 int x=s.pos[u],e=tableQ[u][(r>>35)&31];''')
rep(' if(((r>>48)&3)==0&&recent.count>=4){',''' if(int((r>>54)&15)<backD&&x+1<N&&nr[s.p[x+1]]){
  v=s.p[x+1];int n=min(nr[v],reach);
  int z=int(((r>>29&65535)*n)>>16);
  u=invQ[v][int(((r>>10&65535)*(1+z))>>16)];x=s.pos[u];e=v;
 }else if(((r>>48)&3)==0&&recent.count>=4){''')
pre(' nextK=48;stepK=4;',''' hotP=0;frequent=atoi(envs("HOT","7"));depthD=atoi(envs("DEP","32"));backD=atoi(envs("IN","5"));reach=atoi(envs("REACH","9"));fastD=atoi(envs("FAST","0"));''')
rep('   applyMove(s,h);w.update(s,h,p);return true;', '   applyMove(s,h);w.update(s,h,p);remember(s,h);return true;')
rep('   win.update(s,m,diff);', '   win.update(s,m,diff);remember(s,m);')
rep('    if((iters&511)==0){','''    if(fastD&&hotP&&(iters&255)==0){
     int v=hot[(hotP-1-rng.range(min(depthD,hotP)))&255];rerank(s,v);fillQ(v,shortlist);
    }
    if((iters&511)==0){''')
pre(' BADN=0;\n}', ''' if(getenv("LOG"))fprintf(stderr,"%ld/%ld",accepted,iters);''')
put("lab.cpp")
