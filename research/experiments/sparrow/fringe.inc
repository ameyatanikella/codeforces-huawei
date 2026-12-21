// A state contains the union of two prefixes of precedence-feasible
// orders. At each step choose the first unused item from either order.
// The used set fixes the position and cumulative output tokens. The only
// needed memory of the past for the objective is the last vertex. Store
// two suffix values, one conditioned on each possible next vertex.
// In reverse, use suffix unions, transpose edges and exchange token roles.
struct Fringe{
 struct Entry{int seen;double f[2];short side[2];};
 Entry memo[505][505];
 int x[505],y[505],a[505],b[505],stamp=0;
 ll states=0,arcs=0;int calls=0;bool reverse=false;
 double slope=0,fee=0,soft=0;
 static constexpr double bad=-1.e28;
 double value(int u,int v)const{
  uint32_t e=reverse?junction[v][u]:junction[u][v];
  return (e&524287)*slope-(e>>19)*.000002;
 }
 // If a vertex is the next item in both rows advance both. Skip
 // vertices covered by the opposite prefix to restore the invariant.
 void step(int &i,int &j,int u)const{
  i+=x[i]==u;j+=y[j]==u;
  while(i<N&&b[x[i]]<j)i++;
  while(j<N&&a[y[j]]<i)j++;
 }
 void visit(int i,int j,int k,ll tokens){
  Entry &r=memo[i][j];
  if(r.seen==stamp)return;
  ++states;r.seen=stamp;r.f[0]=r.f[1]=bad;
  for(int d=0;d<(1+int(x[i]!=y[j]));d++){
   int u=d?y[j]:x[i],where=reverse?N-1-k:k;
   int debt=max(0,max(lo[u]-where,where-hi[u]));
   if(debt>(soft?8:0))continue;
   ++arcs;
   double cur=-fee*tokens*(reverse?O[u]:PIN[u])-soft*debt;
   if(k+1==N){r.side[d]=0;r.f[d]=cur;continue;}
   int h=i,l=j;step(h,l,u);
   visit(h,l,k+1,tokens+(reverse?PIN[u]:O[u]));
   auto&z=memo[h][l];
   double left=z.f[0]+value(u,x[h]),right=z.f[1]+value(u,y[l]);
   r.side[d]=right>left;r.f[d]=cur+max(left,right);
  }
 }
 double solve(const vector<int>&src,const vector<int>&dst,double inv,double price,bool rev,vector<int>&ans,double penalty=0){
  reverse=rev;slope=.001*inv;fee=INV_B*price;soft=penalty;
  for(int k=0;k<N;k++){
   int p=rev?N-1-k:k;
   x[k]=src[p];y[k]=dst[p];a[x[k]]=b[y[k]]=k;
  }
  ++calls;++stamp;
  visit(0,0,0,0);
  double *z=memo[0][0].f;
  int d=z[1]>z[0];double total=z[d];
  if(total<bad*.5){ans.clear();return bad;}
  ans.resize(N);
  int i=0,j=0;
  for(int k=0;k<N;k++){
   int u=d?y[j]:x[i];ans[rev?N-1-k:k]=u;
   d=memo[i][j].side[d];step(i,j,u);
  }
  return total;
 }
} fringe;
