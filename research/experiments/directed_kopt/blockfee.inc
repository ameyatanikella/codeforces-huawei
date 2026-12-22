// Contract a -> b. Every third job is now on one side of both, and
// the number assigned to the left has to fit the common slot range.
// Costs below are measured relative to independent legal pair minima.
struct BlockFee{
 ll right[505][505],left[505][505];
 int side[505][505];
 void prepare(){
  for(int a=0;a<N;a++)for(int k=0;k<N;k++){
   ll diff=O[a]*PIN[k]-O[k]*PIN[a];
   int s=(isAnc(a,k)||hi[k]<=lo[a])?-1:(isAnc(k,a)||hi[a]<=lo[k])?1:0;
   ll base=s<0?0:s>0?diff:min(0LL,diff);
   right[a][k]=diff-base;left[a][k]=-base;side[a][k]=s;
  }
 }
 struct Value{ll price,card;int pref;};
 Value operator()(int a,int b)const{
  int l=max(lo[a],lo[b]-1),h=min(hi[a],hi[b]-1);
  int used=0,nl=0,nr=0;
  ll pay=right[a][b],q[505],z[505];
  if(l>h||side[a][b]<0)return {B,0,l};
  for(int k=0;k<N;k++)if(k!=a&&k!=b){
   ll v=left[a][k]+left[b][k];
   ll w=right[a][k]+right[b][k];
   bool pre=side[a][k]<0||side[b][k]<0||hi[k]<=l+1;
   bool post=side[a][k]>0||side[b][k]>0||lo[k]>=h;
   if(pre&&post)return {B,0,l};
   if(pre)pay+=v,used++;
   else if(post)pay+=w;
   else if(v<w)pay+=v,q[nl++]=w-v;
   else pay+=w,z[nr++]=v-w;
  }
  int total=used+nl;
  auto extra=[&](ll *p,int n,int m)->ll{
   if(m<=0)return 0;
   if(m>n)return B;
   if(m<n)nth_element(p,p+m,p+n);
   return accumulate(p,p+m,0LL);
  };
  ll increase=total>h?extra(q,nl,total-h):extra(z,nr,l-total);
  return {pay+increase,increase,clamp(total,l,h)};
 }
} blockFee;
