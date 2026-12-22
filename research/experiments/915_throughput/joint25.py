from pathlib import Path
s=Path('hyb3b.cpp').read_text()
def edit(a,b):
 global s
 assert s.count(a)==1
 s=s.replace(a,b)
edit('static int extraSteps;','static int joint25;\nstatic int extraSteps;')
edit('   anneal(cur,rng,TL*','   joint25=atoi(envs("TUNE","0"));\n   anneal(cur,rng,TL*')
edit(' int g=-1;double low=1e5;', ' int g=-1,secondGap=-1;double low=1e5,secondLow=1e5;')
edit('  if(z<low)g=k,low=z;', '''  if(k==g||k==secondGap)return;
  if(z<low){secondGap=g;secondLow=low;g=k;low=z;}
  else if(z<secondLow)secondGap=k,secondLow=z;''')
edit('  tc=reply.entries(s,g,options,tc);','''  tc=reply.entries(s,g,options,tc);
  if(secondGap>0 && (joint25==1||depth<prevDepth) && (joint25!=3||secondLow<-.25*scal)){
   // Reconnect both surviving weak links. The third cut must close a cycle in route order.
   auto join25=[&](int i,int j){
    if(i==j+1)return;
    auto add25=[&](int k){
     if(tc<60&&(i<j?(k<i||k>j):(k>j&&k<i)))options[tc++]={i,j,k};
    };
    int a=s.p[j-1],b=s.p[i];
    for(int t=0;t<3;t++){
     if(t<PREFN[a])add25(s.pos[PREF[a*24+t]&65535]);
     if(t<nr[b])add25(s.pos[invQ[b][t]]+1);
    }
   };
   join25(g,secondGap);join25(secondGap,g);
  }''')
Path('joint25.cpp').write_text(s)
