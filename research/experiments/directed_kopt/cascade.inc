 // order[t] is the displaced block. dest[t] is where the arriving block
 // lands within the same region. Shift the intervening jobs as a unit.
 int dest[28],permutation[505];
 bool available(int a,int d,int skip=0)const{
  int low=min(a,d),high=max(a,d)+len;
  if(low<0||high>N)return false;
  for(int i=skip;i<size;i++)if(low<=max(order[i],dest[i])+len&&high>=min(order[i],dest[i]))return false;
  return true;
 }
 bool assign(Sum&v,int a,int b,int d){
  auto&p=s->p;
  int i=p[a],j=p[a+len-1],x=p[b],y=p[b+len-1];
  if(!w->freeAll){
   for(int l=0;l<len;l++){
    int k=p[a+l],g=WindowPenalty::distance(k,d+l);
    if(g>8)return false;
    v.d+=w->multiplier[k]*g-w->D[a+l];
   }
   int shift=d<b?len:-len;
   for(int l=d<b?d:b+len;l<(d<b?b:d+len);l++){
    int k=p[l],g=WindowPenalty::distance(k,l+shift);
    if(g>8)return false;
    v.d+=w->multiplier[k]*g-w->D[l];
   }
  }
  auto&A=s->PO;auto&B=s->PP;
  v.c+=(A[b]-A[a])*(B[a+len]-B[a])+(B[a+len]-B[b+len])*(A[a+len]-A[a]);
  uint32_t n=0,o=0;
  auto arc=[&](int u,int x,int y){
   n+=junction[u][y];o+=junction[u][x];
   v.credit+=relief.rebate[u][y]-relief.rebate[u][x];
  };
  int u=job(min(d,b)-1),z=job(max(d,b)+len);
  // Match every replaced boundary to its original source or its replacement.
  if(d==b){
   n=junction[u][i]+junction[j][z];o=junction[u][x]+junction[y][z];
   v.credit+=relief.rebate[u][i]+relief.rebate[j][z]-relief.rebate[u][x]-relief.rebate[y][z];
  }else{
   int l=d<b?d:b+len,h=d<b?b:d+len;
   int first=p[l],last=p[h-1];
   ll delta=(A[a+len]-A[a])*(B[h]-B[l])-(B[a+len]-B[a])*(A[h]-A[l]);
   if(d<b){
    v.c+=delta;
    arc(u,first,i);arc(last,x,z);
    n+=junction[j][first];o+=junction[y][z];
    v.credit+=relief.rebate[j][first]-relief.rebate[y][z];
   }else{
    v.c-=delta;
    arc(u,x,first);arc(last,z,i);
    n+=junction[j][z];o+=junction[y][first];
    v.credit+=relief.rebate[j][z]-relief.rebate[y][first];
   }
  }
  v.g+=int(n&524287)-int(o&524287);v.e+=int(n>>19)-int(o>>19);
  return true;
 }
