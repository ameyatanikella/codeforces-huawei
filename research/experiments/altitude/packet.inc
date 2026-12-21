// A block is removed once. Tighten its start interval against internal
// windows and outside precedence edges, then stop in each direction at
// the first other agent that cannot move by this block's length.
static void settle(State&s,RNG&r,int scans,double stop){
 int idx[505];iota(idx,idx+N,0);
 for(int pass=0;pass<scans&&elapsed()<stop;pass++){
  for(int j=N;j>1;--j)swap(idx[j-1],idx[r.range(j)]);
  int length=1+min(pass,5);
  for(int z=0;z<N;z++){
   int i=s.pos[idx[z]],b=min(N,i+1+r.range(length)),k=b-i;
   int l=0,h=N-k;
   for(int t=i;t<b;t++){
    int u=s.p[t];l=max(l,lo[u]+i-t);h=min(h,hi[u]+i-t);
    for(int v:pred[u])if(s.pos[v]<i)l=max(l,s.pos[v]+1);
    for(int v:succ[u])if(s.pos[v]>=b)h=min(h,s.pos[v]-k);
   }
   for(int t=i-1;t>=l;t--)if(hi[s.p[t]]<t+k){l=t+1;break;}
   for(int t=b;t<h+k;t++)if(lo[s.p[t]]>t-k){h=t-k;break;}
   double best=1.e-13;Move pick;
   for(int j=l;j<=h;j++)if(j!=i){
    Move m;m.a=min(j,i);m.b=j<i?i:b;m.c=max(j,i)+k-1;
    deltaBlock(s,m);
    double d=deltaF(s,m,1);
    if(d>best)best=d,pick=m;
   }
   if(pick.b)applyMove(s,pick);
  }
 }
}
