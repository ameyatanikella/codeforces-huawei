// Sample a new segmentation at each sweep. Only joins between an
// exposed tail and an exposed head are roots of the contracted moves.
// Resample all boundaries after a short block of work.
struct Pieces{
 int tail[505],n=0,head[505],size[505],back[505];
 int picks[505][12],len[505],prob,life,stretch;
 double weight,noise;
 RNG r{80921};
 void setup(){
  prob=atoi(envs("PROB","9"));life=atoi(envs("LIFE","12"));stretch=atoi(envs("DEPTH","2"));
  weight=atof(envs("W",".56"));noise=atof(envs("RAN",".50"));
 }
 void sample(const State&s,double frac){
  double fee=.001+38.*min(.01,s.invQG);
  double keys[505],temp[505];
  for(int i=0;i<N-1;i++){
   int u=s.p[i],v=s.p[i+1];
   double g=(sv(u,v)*s.invQG-.002*rv(u,v)-res[u]-bid[v])/fee;
   keys[i]=temp[i]=g+.2*trust[u]/16.+noise*(r.uni()-.5);
  }
  int k=clamp(int(N*(1.-weight)),0,N-2);
  nth_element(temp,temp+k,temp+N-1);
  int a=0;n=0;fill_n(head,N,0);
  for(int i=0;i<N;i++)if(i+1==N||keys[i]<=temp[k]||i-a>=10){
   tail[n++]=s.p[i];head[s.p[a]]=1;
   size[s.p[a]]=back[s.p[i]]=i-a+1;
   a=i+1;
  }
  int h=0;
  for(int t=0;t<n;t++){
   int u=tail[t],m=0;
   for(int j=0;j<PREFN[u]&&m<12;j++){
    int e=PREF[u*24+j],v=e&65535;
    if(head[v]&&s.pos[v]!=s.pos[u]+1)picks[u][m++]=e;
   }
   len[u]=m;if(m)tail[h++]=u;
  }
  n=h;
 }
 bool move(const State&s,RNG&r,Move&m){
  if(!n)return false;
  int u=tail[r.range(n)],e=picks[u][r.range(1+r.range(len[u]))],v=e&65535;
  int i=s.pos[u]+1,j=s.pos[v];
  if(i==j||i==j+1)return false;
  bool dir=((e>>16)&&r.range(4))?bool(e>>17):bool(r.range(2));
  int k=dir?j:i;
  int step=1+r.range(stretch);
  for(int b=0;b<step;b++){
   k+=dir?size[s.p[k]]:-back[s.p[k-1]];
   if(k<=0||k>=N)break;
  }
  if(k==i||k==j||k<0||k>N||(i>j&&(k<=j||k>=i)))return false;
  m.a=min({i,j,k});m.c=max({i,j,k})-1;m.b=i+j+k-m.a-m.c-1;
  deltaBlock(s,m);return true;
 }
} pieces;
