// A provisional u -> v may become u -> X -> v, where X is a string
// detached elsewhere. Budget for closing its original gap, and estimate
// the displacement bill at each of the two possible destination slots.
// The table suggests only. Reconstruct and test in the current route.
struct CorridorFill{
 int plan=0,stamp=0,serial=0;
 double spent=0;long proposals=0,qualified=0,exact=0,wins=0;int maxLen=0;
 struct Entry{float gain;short head,tail;int tag;};
 Entry table[505][505];
 double reward(int u,int v,double inv){
  unsigned e=junction[u][v];
  return (e&524287)*.001*inv-(e>>19)*.000002;
 }
 void refresh(const State&s,double frac){
  if(!plan||frac<.045||frac>.968)return;
  double started=elapsed();
  stamp=++serial;
  int width=plan&4?11:plan&8?4:7;
  int length=plan&1?1:plan&2?7:3;
  double unit=.001+38*min(.01,s.invQG);
  for(int a=0;a<N;a++){
   int p=a?s.p[a-1]:N,x=s.p[a],l=0,h=N;
   for(int b=a+1;b<=min(N,a+length);b++){
    int y=s.p[b-1],q=b<N?s.p[b]:N;
    l=max(l,lo[y]+a+1-b);h=min(h,hi[y]+a+1-b);
    if(l>h)break;
    double cut=reward(p,q,s.invQG)-reward(p,x,s.invQG)-reward(y,q,s.invQG);
    ll o=s.PO[b]-s.PO[a],r=s.PP[b]-s.PP[a];
    auto cost=[&](int k){
     ll d=(s.PO[k]-s.PO[a])*r-(s.PP[k]-s.PP[a])*o;
     int slot=k-(k>=b?b-a:0);
     int gap=max(0,max(l-slot,slot-h));
     return clamp(d*INV_B,-.3*unit,unit)+unit*min(.55,.056*gap);
    };
    double reliefCut=0;
    if((plan&16)&&p<N&&q<N){
     reliefCut=.61*(relief.rebate[p][q]-relief.rebate[p][x]-relief.rebate[y][q]);
    }
    for(int i=0;i<min(width,nr[x]);i++){
     int u=invQ[x][i],L=s.pos[u]+1;
     if(L>a&&L<=b)continue;
     double partial=cut+reliefCut+reward(u,x,s.invQG);
     double left=cost(L);
     for(int j=0;j<min(width,PREFN[y]);j++){
      int v=PREF[24*y+j]&65535,H=s.pos[v];
      if(u==v||(H>=a&&H<b)||weight[u][v]<-100)continue;
      double value=partial+reward(y,v,s.invQG)-reward(u,v,s.invQG);
      if(!(plan&32))value-=.64*min(left,cost(H))+.18*unit*abs(L-H)/N;
      Entry&e=table[u][v];
      if(e.tag!=stamp||value>e.gain)e={float(value),short(x),short(y),stamp};
     }
    }
   }
  }
  spent+=elapsed()-started;
 }
 double fix(int x,int y,double unit)const{
  if(!stamp)return 0;
  const Entry&e=table[x][y];
  if(e.tag!=stamp)return 0;
  return clamp(double(e.gain)+(plan&16?.12:.06)*unit,0.,.58*unit);
 }
 int suggest(const State&s,int g,Chronicle::Trio*opt,int tc){
  if(!stamp||plan&1024)return tc;
  int u=s.p[g-1],v=s.p[g];
  const Entry&e=table[u][v];
  if(e.tag!=stamp)return tc;
  ++proposals;
  int a=s.pos[e.head],b=s.pos[e.tail]+1;
  if(b<=a||(g>=a&&g<=b)||tc>=62)return tc;
  if(!(plan&2048)&&b-a>9)return tc;
  if((plan&4096)&&e.gain<-.10*scal)return tc;
  if(plan&65536){
   ++exact;maxLen=max(maxLen,b-a);
   Move m;m.a=min(a,g);m.b=g<a?a:b;m.c=max(b,g)-1;
   deltaBlock(s,m);
   vector<int> z=s.p;
   rotate(z.begin()+m.a,z.begin()+m.b,z.begin()+m.c+1);
   ll G,E;fullGEi(z,G,E);
   int start=g<a?g:g-(b-a);
   if(z[start]!=e.head||z[start+b-a-1]!=e.tail||z[start-1]!=u||z[start+b-a]!=v)abort();
   ll d=(s.PO[g]-s.PO[a])*(s.PP[b]-s.PP[a])-(s.PP[g]-s.PP[a])*(s.PO[b]-s.PO[a]);
   if(s.Gi+m.dGi!=G||s.Ei+m.dEi!=E||s.cost+m.dC!=fullCost(z)||m.dC!=d)abort();
  }
  ++qualified;
  opt[tc++]={g,a,b};
  return tc;
 }
} fillGap;
