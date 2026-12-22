// A gap and the other gaps that compete with it form a neighborhood.
// Starting from one gap, follow possible new outgoing and incoming
// assignments back to their present owners. Rebuild the group as the
// current assignment changes, allowing repairs outside the group.
struct Sector{
 int mode=0,stamp=0,joined[505]{};
 RNG r{319270315};
 int center=-1;
 TEST
 void make(const State&s,double f,long it){
  if(!(mode&1)||f<(mode&128?.035:mode&256?.60:.283)||f>.965)return;
  int length=mode&8?2048:mode&16?65536:8192;
  if(!(it&(length-1))||center<0){
   int u=BADN&&!(mode&512)?BADA[r.range(BADN)]:r.range(N);
   int size=min(N,mode&2?18:mode&4?143:57);
   int st=s.pos[u];
   center=u;na=0;++stamp;
   auto add=[&](int v){
    if(v>=0&&v<N&&na<size&&joined[v]!=stamp)
     joined[v]=stamp,active[na++]=v;
   };
   add(u);
   for(int i=0;na<size;i++){
    if(mode&1024){add(r.range(N));continue;}
    if(mode&2048){add(s.p[(st+N+(i&1?1:-1)*(i/2+1))%N]);continue;}
    if(i>=na){add(r.range(N));if(i>=na){i--;continue;}}
    int a=active[i],g=s.pos[a]+1,b=s.at(g);
    for(int j=0;j<3;j++){
     int q=j<2?j:2+r.range(4);
     if(PREFN[a]>q){
      int x=PREF[a*24+q]&65535;
      add(s.at(s.pos[x]-1));
     }
     if(b>=0&&nr[b]>q)add(invQ[b][q]);
    }
    if(!(mode&4096)){add(b);add(s.at(g-2));}
    if(recent.count&&!(mode&8192)){
     int k=r.range(recent.count),v=recent.next[a][k];
     if(v>=0)add(s.at(s.pos[v]-1));
     if(b>=0)add(chronicle.parent[b][k]);
    }
   }
   SNAP
   for(int i=0;i<na;i++)group[i]=active[i];
   count=na;
  }else if(!(it&8191)){
   na=count;copy_n(group,na,active);
  }
  activeP=mode&32?13:mode&64?4:8;
 }
 int count=0,group[505];
} sector;
