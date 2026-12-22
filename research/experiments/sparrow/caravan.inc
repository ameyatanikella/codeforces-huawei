// Keep stretches shared with an archived route intact for a short walk.
// All cuts go between pieces until the final unrestricted repair.
struct Caravan{
 OPTIONS
 int first[505],last[505],head[505],tail[505];
 int go(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double invT){
  int id=r.range(recent.count),other=r.range(recent.count);
  int n=0;
  START
  for(int k=0,j=0;k<N;k++){
   int x=s.p[k],y=s.at(k+1);
   if(y!=-1&&!(mode&2)&&recent.next[x][id]==y
       &&(!(mode&4)||recent.next[x][other]==y)
       &&(!(mode&8)||trust[x]>=12)&&k-j<((mode&16)?4:15))continue;
   head[n]=s.p[j];tail[n]=s.p[k];
   for(int h=j;h<=k;h++)first[s.p[h]]=head[n],last[s.p[h]]=tail[n];
   n++;j=k+1;
  }
  PIECES
  if(n<3)return 0;
  int accepted=0,goal=mode&32?1024:mode&64?96:384;
  double heat=(mode&128?1.38:mode&256?.64:1.)/invT;
  int reset=0;
  for(int t=0;t<goal;t++){
   int at=r.range(n),u=tail[at],v=head[at];
   uint64_t q=r.next();
   if((q&1)&&nr[v]){
    int p=invQ[v][(q>>8&7)%min(8,nr[v])];
    if((mode&512)&&last[p]!=p)continue;
    u=last[p];
   }else{
    int p=tableQ[u][q>>8&31]&65535;
    if((mode&512)&&first[p]!=p)continue;
    v=first[p];
   }
   if(first[u]==v)continue;
   int i=s.pos[u]+1,j=s.pos[v];if(i==j)continue;
   int back=s.pos[first[u]],front=s.pos[last[v]]+1;
   if((q&4)&&back>0)back=s.pos[first[s.p[back-1]]];
   if((q&8)&&front<N)front=s.pos[last[s.p[front]]]+1;
   for(int h=0;h<2;h++){
    int k=((q>>1&1)^h)?front:back;
    if(i>j&&(k<=j||k>=i))continue;
    int a=min({i,j,k}),d=max({i,j,k}),c=i+j+k-a-d;
    Move m;m.a=a;m.b=c;m.c=d-1;
    deltaBlock(s,m);
    int old=w.before(m);
    double room=deltaF(s,m,1,price)+coins[q>>(16+12*h)&4095]*heat;
    TEST
    bool ending=(mode&1024)&&t>=goal*7/8&&reset<2;
    if(room+old*pressure<=-(ending?.22:0.)*scal)continue;
    int e=w.delta(s,m,old,[](int){return false;});
    if(e==w.forbidden||!precedenceBlock(s,m))continue;
    double gain=room-e*pressure;
    if(gain>0){
     if(tide.avoid(s,m,gain))continue;
     turn(s,w,m,e);tide.record(s);accepted++;
     if(!w.total)offerBest(s);
     VERIFY
     break;
    }else if(ending&&gain>-.22*scal){
     ++reset;prevDepth=layers;extension=recovery/invT;
     if(chainStep(s,w,m,room,price,pressure,prevDepth)){
      THAW
      tide.record(s);if(!w.total)offerBest(s);
      return 1+accepted;
     }
    }
   }
  }
  return accepted;
 }
} caravan;
