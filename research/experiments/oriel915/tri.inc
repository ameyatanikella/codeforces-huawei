// A continuation repairs a join at g. The outgoing and incoming
// shortlists give two other cuts in addition to the local gap choices.
// An arc from the second exposed tail or to the second exposed head
// can land far from either endpoint.
struct Triangle {
 int mode,top,width,limit,step;
 int extra(const State&s,int g,Chronicle::Trio*opt,int used,int depth){
  int a=s.p[g-1],b=s.p[g];
  if(!mode||depth+limit<prevDepth)return used;
  int n0=min(top,PREFN[a]),n1=min(top,nr[b]);
  int total=0;
  auto offer=[&](int i,int j,int k){
   if(i==j||i==k||k==j||i==j+1||used>=61)return;
   if(i<j?(i<k&&k<j):(k<j||k>i))return;
   int p=i<j?(k>j?i:j):j+i-k;
   int x=i==g?a:s.p[i-1],y=j==g?b:s.p[j];
   if(max(lo[y],lo[x]+1)>p+8||min(hi[y],hi[x]+1)<p-8)return;
   opt[used++]={i,j,k};++total;
  };
  if(mode&1)for(int i=n0-1;i>=0;i--)for(int j=n1-1;j>=0;j--){
   int k=s.pos[PREF[a*24+i]&65535],q=s.pos[invQ[b][j]]+1;
   offer(g,k,q);
  }
  if(mode&2)for(int t=2*top-1;t>=0;t--){
   int i=g,j=g;
   if(t%2==0){
    if(t/2>=n0)continue;
    j=s.pos[PREF[a*24+t/2]&65535];
   }else{
    if(t/2>=n1)continue;
    i=s.pos[invQ[b][t/2]]+1;
   }
   if(i==j||i==j+1)continue;
   if(i==g&&j){
    int u=s.p[j-1];
    for(int c=min(width,PREFN[u])-1;c>=0;c--)offer(i,j,s.pos[PREF[u*24+c]&65535]);
   }else if(j==g&&i<N){
    int v=s.p[i];
    for(int c=min(width,nr[v])-1;c>=0;c--)offer(i,j,s.pos[invQ[v][c]]+1);
   }
  }
  if(mode&4){
   for(int t=0;t<min(4,top);t++){
    if(t<n0){
     int j=s.pos[PREF[a*24+t]&65535];
     offer(g,j,j+coalFwd[s.p[j]]);offer(g,j,g-coalBwd[a]);
    }
    if(t<n1){
     int i=s.pos[invQ[b][t]]+1;
     offer(i,g,g+coalFwd[b]);offer(i,g,i-coalBwd[s.p[i-1]]);
    }
   }
  }
  return used;
 }
} tri;
