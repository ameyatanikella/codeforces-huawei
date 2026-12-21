// Only the primal walk can owe a dependency. Every incumbent must be clean.
struct OpenEdges{
 int left[40],right[40],k=0;
 int cap=atoi(envs("CAP0","5")),stride=atoi(envs("FIX","71")),span=atoi(envs("SPAN","24"));
 double amount=atof(envs("PRICE","1.2")),base=atof(envs("BASE0",".4")),limit=atof(envs("UNTIL",".892"));
 int n0=0,direct=0,escapes=0,calls=0,max0=0;
 ll total=0,restores=0,stuck=0;
 // Return the number of previously broken arcs that have to flip to legal.
 int fixes(const State&s,const Move&m)const{
  int z=0;
  for(int j=0;j<k;j++)z+=s.pos[right[j]]>=m.a&&s.pos[right[j]]<m.b&&s.pos[left[j]]>=m.b&&s.pos[left[j]]<=m.c;
  return z;
 }
 void done(const State&s){
  for(int j=k-1;j>=0;j--)if(s.pos[left[j]]<s.pos[right[j]]){
   --k;left[j]=left[k];right[j]=right[k];++restores;
  }
 }
 bool cross(const State&s,const Move&m,int fixed,double room,double price){
  if(k-fixed>=cap||room<=price)return false;
  int count=k;
  auto insert=[&](int a,int b){
   if((room-=price)<=0.||count-fixed>=cap||s.pos[b]-s.pos[a]>span)return false;
   left[count]=a;right[count++]=b;
   return true;
  };
  if(m.b-m.a<=m.c-m.b+1){
   for(int i=m.a;i<m.b;i++)for(int v:succ[s.p[i]]){
    int p=s.pos[v];if(p>=m.b&&p<=m.c&&!insert(s.p[i],v))return false;
   }
  }else{
   for(int i=m.b;i<=m.c;i++)for(int v:pred[s.p[i]]){
    int p=s.pos[v];if(p>=m.a&&p<m.b&&!insert(v,s.p[i]))return false;
   }
  }
  if(k==count)abort();
  n0+=count-k;k=count;return true;
 }
 bool proposeFix(const State&s,RNG&r,Move&m){
  int i=r.range(k);++direct;
  m.a=s.pos[right[i]];m.c=s.pos[left[i]];
  int d=1+r.range(min(4,m.c-m.a));
  m.b=r.range(2)?m.c+1-d:m.a+d;
  deltaBlock(s,m);
  return true;
 }
 void collect(const State&s){
  ++calls;total+=k;max0=max(max0,k);
  if(k)escapes++;
 }
 void verify(const State&s){
  int inverted=0;
  for(int v=0;v<N;v++)for(int u:pred[v])inverted+=s.pos[u]>s.pos[v];
  if(inverted!=k||k>cap)abort();
  for(int i=0;i<k;i++)if(s.pos[left[i]]<=s.pos[right[i]])abort();
 }
} debt;
