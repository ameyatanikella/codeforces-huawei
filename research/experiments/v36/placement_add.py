def direction(model=True,recent=True,fixed=None,trace=False,tietest=True):
    global s
    if model:
        add('static void rerank(const State&s,int u){',inc('placement'))
        add('   if(mainPass&&shortlist)net.save(s,frac);','   if(mainPass&&shortlist&&!(iters&32767))placement.sample(s);')
        expression='placement.predict(u,v,i,j,du,dv,(dCu-dCv)*(INV_B/scale),penV<=penU)'
        if fixed is None:
            expression='(atoi(envs("LISTW","1"))?'+expression+':penV<=penU)'
        rep('int entry=((penV<=penU?2:1)<<16)|v;', 'int entry=(('+expression+'?2:1)<<16)|v;')
    if recent:
        rep(' int next[505][16];',' int next[505][16];\n int16_t rank[505][16];')
        rep('next[s.p[i]][slot]=s.at(i+1);','next[s.p[i]][slot]=s.at(i+1),rank[s.p[i]][slot]=i;')
        if fixed is None:
            policy='atoi(envs("SIDEW","1"))'
            target='atoi(envs("LENGTHW","0"))'
        else:policy,target=map(str,fixed)
        for rand,u,v,pick,gap in [
            ('r','x','y','((r>>56)*recent.count)>>8',' if(int((r>>43)&7)<coalP)gap=side?coalFwd[v]:coalBwd[u];'),
            ('a','i-1','j','(a>>56)*recent.count>>8',' int gap=int(a>>43&7)<coalP?(side?coalFwd[v]:coalBwd[u]):1+int(((a>>50)*nShift)>>14);')]:
            quick=rand=='r'
            line=' if(int((r>>47)&7)<oldP&&recent.count>=4){' if quick else ' if(int(a>>46&7)<oldP&&recent.count>=4){'
            if target!='0':
                add(line,' int destination=-1;')
            code=f'''  int l={pick};
  v=recent.next[u][l];if(v<0)return false;
  int request=recent.rank[u][l];
  int sideScore=(2*request+1-({u})-s.pos[v])*(({u})+1-s.pos[v]);
  e=v;'''
            if tietest:code=code.replace("int sideScore=",f"int sideScore=({u})==s.pos[v]+1?0:")
            if policy=='1': code+='\n  if(sideScore)e|=(sideScore>0?2:1)<<16;'
            else:code+='\n  if('+policy+'&&sideScore)e|=(sideScore*'+policy+'>0?2:1)<<16;'
            if target!='0':code+='\n  destination=request;'
            rep('  v=recent.next[u]['+pick+'];if(v<0)return false;\n  e=v;',code)
            if target!='0':
                choose=f''' if({target}&&destination>=0&&({u})>{v}&&({rand}>>40&3)){{
  int g=side?({u})-destination:destination-{v}+1;
  gap=clamp(g,1,({u})-{v});
 }}'''
                rep(gap,gap+'\n'+choose)
    if trace:
        add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"PLACED %d %d\n",placement.n,placement.it);''')
