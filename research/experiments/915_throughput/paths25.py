from pathlib import Path
s=Path('hyb3b.cpp').read_text()
def rep(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
rep('static int multiK,nShift;', 'static int multiK,nShift,paths25;')
rep('   anneal(cur,rng,TL*','   paths25=N>=50&&!WARM?atoi(envs("TUNE","0")):0;\n   anneal(cur,rng,TL*')
rep(' int a=b-l,d=c+q;', ''' if(paths25&1){
  int p=r.range(min(b,9))+1,h=r.range(min(N-c,9))+1;
  auto left=[&](int n){int f=s.at(b-n-1);return wEdge(f,s.p[b])-wEdge(f,s.p[b-n]);};
  auto right=[&](int n){int f=s.at(c+n);return wEdge(s.p[c-1],f)-wEdge(s.p[c+n-1],f);};
  if(l>=1&&l<=b&&left(p)>left(l))l=p;
  if(q>=1&&q<=N-c&&right(h)>right(q))q=h;
 }
 int a=b-l,d=c+q;''')
rep(' for(int t=0;t<multiK;t++){',''' int count25=multiK+((paths25&2)&&y<N&&recent.count>=4);
 for(int t=0;t<count25;t++){''')
rep('  if(w<mn||w>mx)break;','''  if(t==multiK){
   int v2=recent.next[y][(b&255)*recent.count>>8];
   if(v2<0)break;
   w=s.pos[v2];
  }
  if(w<mn||w>mx)break;''')
rep(' if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)return false;', ''' if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8){
  if(!(paths25&4))return false;
  side=!side;
  if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)return false;
 }''')
rep(' if(kept<0)return false;\n k=kept;', ''' if(kept<0)return false;
 k=kept;''')
rep('   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)', '''   if((paths25&8)&&!(iters&8191)&&shortlist){
    int fresh25=0;
    for(int i=0;i+1<N;i++){
     int u=s.p[i],v=s.p[i+1];
     if(!(flow.known[u][v/64]>>(v&63)&1))++fresh25;
    }
    // Open a wider shortlist for one sampling period when novelty is low.
    int width25=fresh25<N/50&&frac<.84?min(20u,shortlist*2):shortlist;
    for(int u=0;u<N;u++)fillQ(u,width25);
   }
   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)''')
Path('paths25.cpp').write_text(s)
