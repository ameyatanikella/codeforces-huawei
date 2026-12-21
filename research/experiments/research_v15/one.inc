// One foreign successor edge. The two parental matchings decompose into
// alternating cycles. Exactly one cycle can be split, along a proper run.
// Other cycles can switch sides only as a whole. While walking from the
// dummy, commit each intact cycle on first use. Prune repeated vertices,
// violated position windows and premature returns to the dummy.
struct One {
 int id[501],choice[501],next[501],u[501],v[501],seen[501]={};
 V path;
 long long total=0,distinct=0,windowOK=0,valid=0,beats=0;
 double base,best;
 void visit(int x,int i){
  if(i==n){
   // The partial function already extends to a bijection, and the only
   // unvisited target is the dummy, so the final return is forced.
   windowOK++;
   double s=points(path);
   if(s>=0)valid++;
   if(s>base+1.e-9)beats++;
   best=max(best,s);return;
  }
  int c=id[x];
  if(c<0||choice[c]>=0){
   int y=c<0?next[x]:choice[c]?v[x]:u[x];
   if(y==n||seen[y]||i<lo[y]||i>hi[y])return;
   seen[y]=1;path[i]=y;visit(y,i+1);seen[y]=0;
  }else{
   for(int z=0;z<2;z++){
    int y=z?v[x]:u[x];
    if(y==n||seen[y]||i<lo[y]||i>hi[y])continue;
    choice[c]=z;
    seen[y]=1;path[i]=y;visit(y,i+1);seen[y]=0;
    choice[c]=-1;
   }
  }
 }
 void solve(const V&a,const V&b,const vector<V>&cycles,double ref){
  base=best=ref;path.resize(n);
  for(int j=0;j<=n;j++){u[j]=next[j]=a[j];v[j]=b[j];choice[j]=id[j]=-1;}
  for(int j=0;j<int(cycles.size());j++)for(int x:cycles[j])id[x]=j;
  for(int j=0;j<int(cycles.size());j++){
   const V &c=cycles[j];int m=int(c.size());
   if(m<3)continue;
   for(int x:c)id[x]=-1;
   for(int s=0;s<m;s++){
     int first=c[s];
     for(int d=1;d<m-1;d++){
       int last=c[(s+d)%m];
       next[c[(s+d-1)%m]]=b[c[(s+d-1)%m]];
       next[last]=a[first];
       distinct++;total+=1LL<<(cycles.size()-1);
       visit(n,0);
     }
     for(int x:c)next[x]=a[x];
   }
   for(int x:c)id[x]=j;
  }
 }
};
