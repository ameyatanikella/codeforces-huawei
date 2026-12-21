// Given a complete permutation, force one agent into a feasible slot,
// preserving the order of the rest. The affected slots all move by one,
// so a pair of first-blocker scans gives the entire feasible range.
void descend(State&s,RNG&r,int scans,double stop){
 int idx[505];iota(idx,idx+N,0);
 for(int pass=0;pass<scans&&elapsed()<stop;pass++){
  for(int j=N;j>1;--j)swap(idx[j-1],idx[r.range(j)]);
  for(int z=0;z<N;z++){
   int u=idx[z],i=s.pos[u],l=lo[u],h=hi[u];
   for(int v:pred[u])l=max(l,s.pos[v]+1);
   for(int v:succ[u])h=min(h,s.pos[v]-1);
   for(int t=i-1;t>=l;t--)if(hi[s.p[t]]<=t){l=t+1;break;}
   for(int t=i+1;t<=h;t++)if(lo[s.p[t]]>=t){h=t-1;break;}
   double best=1.e-13;Move pick;
   for(int k=l;k<=h;k++)if(k!=i){
    Move m;m.a=min(k,i);m.b=k<i?i:i+1;m.c=max(k,i);
    deltaBlock(s,m);
    double d=deltaF(s,m,1);
    if(d>best)best=d,pick=m;
   }
   if(pick.b)applyMove(s,pick);
  }
 }
}
