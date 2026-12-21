# Mirror edge runs and the previous feedback sample. Coalitions and BADA
# are rebuilt on this iteration, after arch(), so transpose before arch too.
inject(' flip(s);flip(BEST);w.init(s);',''' swap(coalFwd,coalBwd);
 if(memory0.seen){
  Survival tmp{};
  tmp.seen=memory0.seen;
  fill_n(tmp.last,N,-1);
  for(int a=0;a<N;a++){
   int b=memory0.last[a];
   if(b>=0)tmp.last[b]=a,tmp.n[b]=memory0.n[a];
  }
  memory0=tmp;
 }
 if(flow.periods){
  int old[505];fill_n(old,N,N);
  for(int a=0;a<N;a++){
   old[flow.prev[a]]=a;
   flow.place[a]=N-1-flow.place[a];
  }
  copy_n(old,N,flow.prev);
  for(int a=0;a<N;a++){
   flow.known[a][N/64]&=~(1ULL<<(N%64));
   for(int b=0;b<a;b++){
    auto&x=flow.known[a][b/64];auto&y=flow.known[b][a/64];
    if(((x>>(b%64))^(y>>(a%64)))&1)x^=1ULL<<(b%64),y^=1ULL<<(a%64);
   }
  }
 }''')
i=s.index('for(int a=0;a<N;++a){\n     BESTV')
j=s.index('    refreshBad(s);',i)
body=s[i:j]
s=s[:i]+'refreshValues(s);\n'+s[j:]
inject('static void mirror(', 'static void refreshValues(const State&s){\n '+body+'}')
change(' makeCandidates();initQ(shortlist);prepareIncoming();',' makeCandidates();initQ(shortlist);prepareIncoming();\n refreshValues(s);refreshBad(s);')
