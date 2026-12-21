 RNG gen{71236513};
 int spread=atoi(envs("SPREAD","28")),chunks=atoi(envs("CHUNK","3")),ratio=atoi(envs("RATIO","2"));
 // Slide a block across a range. The DP can return the block
 // at any earlier intermediate point in that same range.
 void slide(const State&s,short *p){
  int left=gen.range(spread/2+1);
  for(;left+2<N;){
   int width=3+gen.range(spread),right=min(N,left+width);
   int len=min(right-left-1,1+gen.range(1+gen.range(chunks)));
   bool rev=gen.next()&1;
   int l=left,r=right;
   if(rev){
    for(int j=r-len;j<r;j++)for(int u:pred[p[j]])if(s.pos[u]<r-len)l=max(l,s.pos[u]+1);
   }else{
    for(int j=l;j<l+len;j++)for(int u:succ[p[j]])if(s.pos[u]>=l+len)r=min(r,s.pos[u]);
   }
   if(r-l>len)rotate(p+l,p+(rev?r-len:l+len),p+r);
   left=right+gen.range(2);
  }
 }
