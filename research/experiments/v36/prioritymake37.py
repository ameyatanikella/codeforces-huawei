def priority37(track=True):
    rep('static int BADA[505],BADN=0;', 'static int BADA[4096],BADN=0;')
    add('static void refreshBad(const State&s){',inc('../v37/priority'))
    rep('static void refreshBad(const State&s){','static void refreshBad(const State&s,double phase=1.){')
    add(' BADN=max(1,min(n,N/10));',' if(focus.tau>=0&&n>0&&phase>=focus.start){focus.list(key,n);return;}')
    rep('    refreshBad(s);','    refreshBad(s,frac);')
    for x in ['r','a']:
        rep('u=BADA[(('+x+'>>16&65535)*BADN)>>16];','u=focus.choose(s,'+x+');')
    if track:
        add(' int anchor=-1,next=-1,sign=1;', ' long long trails=0,change=0,uses=0,local=0,distinct=0,refresh=0;')
        add('  if(!travel)return u;', '  ++uses;')
        add('   if(kind==0)sign=b&32?1:-1;', '   ++trails;change+=changed;')
        add('  anchor=u;next=s.at(s.pos[u]+1);', '  local+=u!=BADA[((b>>16&65535)*BADN)>>16];')
        add('  for(int i=0;i<BADN;i++)BADA[i]=key[slot[i]].second;', '  ++refresh;++distinct;for(int i=1;i<BADN;i++)distinct+=slot[i]!=slot[i-1];')
        add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"FOCUS %lld %lld %lld %lld %lld %lld\n",focus.uses,focus.trails,focus.change,focus.local,focus.distinct,focus.refresh);''')
