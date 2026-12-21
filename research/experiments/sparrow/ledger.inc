struct Recipes{
 int cfg;
 // A recipe remembers the two cuts that repaired an open connection.
 struct R{
  short x=-1,y=-1;
  bool operator==(const R&r)const{return x==r.x&&y==r.y;}
 };
 struct Row{
  R cand[4];
  void remember(R a){
   if(a==cand[0])return;
   for(int i=3;i>0;--i)cand[i]=cand[i-1];cand[0]=a;
  }
 }out[505],in[505];
 R pair0[505][505];
 long long epoch=0;
 struct Skip{uint64_t label;int expire;float gain;};
 Skip seen[32768]={};
 R record(const State&s,int g,const Move&m){
  int j=g==m.a?m.b:g==m.b?m.c+1:m.a;
  int k=m.a+m.b+m.c+1-g-j;
  return{short(s.at(j)),short(s.at(k-1))};
 }
 void save(int u,int v,R a){
  if(a.x<0||a.y<0||u==a.y||v==a.x)return;
  out[u].remember(a);in[v].remember(a);pair0[u][v]=a;
 }
 void reset(){
  for(int i=0;i<N;i++){
   out[i]=Row{};in[i]=Row{};
   fill_n(pair0[i],N,R{});
  }
  epoch+=1000;
 }
 int add(const State&s,int g,Chronicle::Trio*dst){
  int u=s.p[g-1],v=s.p[g],n=0;
  auto add=[&](int i,int j,int k){
   if(i<j?(k<i||k>j):(k>j&&k<i))dst[n++]={i,j,k};
  };
  auto app=[&](R a){
   if(a.x<0)return;
   int j=s.pos[a.x],k=s.pos[a.y]+1;
   if(j==g||k==g)return;
   add(g,j,k);
  };
  if(cfg&2)app(pair0[u][v]);
  if(cfg&4)for(int h=0;h<(cfg&8?4:2);h++){app(out[u].cand[h]);app(in[v].cand[h]);}
  if(cfg&16){
   int len=cfg&32?5:2;
   for(int a=0;a<min(len,PREFN[u]);a++){
    int j=s.pos[PREF[24*u+a]&65535];if(j==g||j+1==g)continue;
    for(int b=0;b<min(nr[v],len);b++){
     int k=s.pos[invQ[v][b]]+1;
     if(k!=g)add(g,j,k);
    }
    if(j>0){
     int w=s.p[j-1];
     for(int b=0;b<min(3,PREFN[w]);b++)add(g,j,s.pos[PREF[24*w+b]&65535]);
    }
   }
   for(int a=0;a<min(len,nr[v]);a++){
    int i=s.pos[invQ[v][a]]+1;if(i==g||i==g+1||i>=N)continue;
    int w=s.p[i];
    for(int b=0;b<min(nr[w],3);b++)add(i,g,s.pos[invQ[w][b]]+1);
   }
  }
  return n;
 }
 uint64_t key(const State&s,const Move&m)const{
  auto q=[&](int i){return (uint64_t(s.at(i-1)+1)<<9)|(s.at(i)+1);};
  return (q(m.a)<<36)|(q(m.b)<<18)|q(m.c+1);
 }
} recipes;
