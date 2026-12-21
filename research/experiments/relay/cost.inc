// Find the minimum-bill extension for a small tight instance. Once the
// scheduled set is known its token count is independent of its order.
static bool minBill(){
 if(n>20||answer.score>-1e90)return false;
 int size=1<<n,need[M]={};
 vector<I> dp(size,cap+1),tok(size);vector<unsigned char> last(size);
 for(int i=1;i<=n;i++)for(int p:job[i].before)need[i]|=1<<(p-1);
 dp[0]=base;
 for(int S=0;S<size;S++){
  if(dp[S]>cap)continue;
  int k=__builtin_popcount(unsigned(S));
  for(int rem=(size-1)^S;rem;rem&=rem-1){
   int j=__builtin_ctz(rem)+1;
   auto&x=job[j];
   if(k<x.lo||k>x.hi||(need[j]&~S))continue;
   int T=S|(1<<(j-1));
   I cost=dp[S]+tok[S]*x.rate;
   if(cost<dp[T]){dp[T]=cost;tok[T]=tok[S]+x.len;last[T]=j;}
  }
 }
 if(dp.back()>cap)return false;
 int out[M],s=size-1;
 for(int k=n;k-->0;){out[k]=last[s];s^=1<<(out[k]-1);}
 return answer.evaluate(out);
}
