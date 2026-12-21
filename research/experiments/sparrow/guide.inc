// Guided local search. Increment the penalties of a few stubborn joins.
// Prior penalties decay. Actual answers always use the true objective.
struct Guide{
 int mode=0;
 double strength=0,next=0,fade,step;
 float level[505][505],rebate[505][505];
 vector<pair<short,short>> seen;
 int timer=0;
 void init(){
  mode=atoi(envs("MODE","0"));
  next=(mode&1?.18:mode&2?.62:.39);
  fade=mode&4?.995:mode&8?.85:.962;
  step=mode&16?.010:mode&32?.052:.024;
  strength=0.;
 }
 void flip(){
  for(auto [i,j]:seen)rebate[i][j]=0;
  for(auto &ij:seen){
   auto [i,j]=ij;
   if(i<j||level[j][i]==0)swap(level[i][j],level[j][i]);
   swap(ij.first,ij.second);
  }
  // Reverse pairs which were both active must only exchange prices once.
 }
 void update(const State&s,double frac){
  if(frac<next)return;
  next=frac+(mode&64?.00063:mode&128?.007:.0022);
  strength=clamp((.977-frac)*16.,0.,1.);
  if(strength==0.)return;
  int before=0;
  for(auto [x,y]:seen){
   level[x][y]*=fade;
   if(level[x][y]<.023)level[x][y]=rebate[x][y]=0;
   else seen[before++]={x,y};
  }
  seen.resize(before);
  int count=max(1,N/(mode&256?24:mode&512?200:76));
  pair<double,int>key[505];
  for(int i=0;i<N-1;i++){
   int u=s.p[i],v=s.p[i+1];
   double p=level[u][v];
   double gap=(res[u]+bid[v]-sv(u,v)*s.invQG+.002*rv(u,v))/scal;
   double stale=trust[u]*.0625;
   double base=max(.01,.105+gap);
   if(mode&1024)base=.15;
   if(mode&2048)base=max(.01,.23-gap);
   if(!(mode&4096))base*=.5+stale;
   if(mode&8192)base*=1.4-stale;
   double utility=base/(1.+p);
   if(mode&16384)utility=base-step*p;
   key[i]={utility,i};
  }
  nth_element(key,key+count,key+N-1,greater<pair<double,int>>());
  for(int j=0;j<count;j++){
   int i=key[j].second,u=s.p[i],v=s.p[i+1];
   if(!level[u][v])seen.emplace_back(u,v);
   level[u][v]+=1;
  }
  for(auto [x,y]:seen)rebate[x][y]=float(-min(.24,level[x][y]*step)*strength*scal);
 }
 inline double local(int x,int y,int z,int A,int B,int C)const{
  return rebate[x][B]+rebate[y][C]+rebate[z][A]-rebate[x][A]-rebate[y][B]-rebate[z][C];
 }
 inline double add(const State&s,const Move&m)const{
  if(!strength)return 0.;
  int a=m.a,b=m.b,c=m.c;
  if(!m.type)return local(a?s.p[a-1]:N,s.p[b-1],s.p[c],s.p[a],s.p[b],c+1<N?s.p[c+1]:N);
  auto cross=[&](int i,int j){
   int x=i?s.p[i-1]:N,y=s.p[j-1],v=s.p[i],w=j==N?N:s.p[j];
   return rebate[x][w]+rebate[y][v]-rebate[x][v]-rebate[y][w];
  };
  if(m.type==2)return cross(a,m.j)+cross(b,c+1);
  if(a+1==c)return local(a?s.p[a-1]:N,s.p[a],s.p[c],s.p[a],s.p[c],c+1<N?s.p[c+1]:N);
  return cross(a,c)+cross(a+1,c+1);
 }
} guide;
