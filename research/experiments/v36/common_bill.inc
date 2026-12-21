// Minimum sum of the token interactions incident to the participating
// jobs. In a real order every outsider must use the same side of a join.
struct JointBill{
 static constexpr ll huge=1LL<<61;
 unsigned char side[505][505];
 ll minimum[505];
 struct Bound{ll cost;int start;};
 Bound combine(int a,int b)const{
  int early=lo[a],late=hi[a],count=0,fixed=0,negative=0;
  ll out=O[a],rate=PIN[a],value=0,list[505];
  if(b>=0){
   if(side[a][b]&1)return {huge,-1};
   early=max(early,lo[b]-1);late=min(late,hi[b]-1);
   rate+=PIN[b];out+=O[b];value=2*O[a]*PIN[b];
  }
  int v=b<0?a:b;
  for(int i=0;i<N;i++)if(i!=a&&i!=b){
   int f=side[a][i]|side[v][i];
   if(f==3)return {huge,-1};
   ll x=O[i]*rate,y=out*PIN[i];
   if(f==1){value+=x;++fixed;}
   else if(f==2)value+=y;
   else{list[count++]=x-y;negative+=x<y;value+=min(x,y);}
  }
  int l=max(0,early-fixed),r=min(count,late-fixed);
  if(l>r)return {huge,-1};
  int t=clamp(negative,l,r);
  if(t!=negative){
   if(t&&t<count)nth_element(list,list+t,list+count);
   if(t<negative)for(int i=t;i<count;i++)value-=min(0LL,list[i]);
   else for(int i=0;i<t;i++)value+=max(0LL,list[i]);
  }
  return {value,fixed+t};
 }
 void init(){
  for(int a=0;a<N;a++){
   for(int i=0;i<N;i++){
    side[a][i]=(isAnc(a,i)||hi[i]<=lo[a])?1:(isAnc(i,a)||hi[a]<=lo[i])?2:0;
   }
   minimum[a]=combine(a,-1).cost;
  }
 }
 double taxAt(int a,int b)const{
  auto c=combine(a,b);
  return c.cost==huge?1.e5:INV_B*(c.cost-minimum[a]-minimum[b]);
 }
} combineFee;
