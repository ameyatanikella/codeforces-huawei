// Open a particular weak transition. Request strong replacements for the
// first and the last end at once, or close the open segment with a second
// suggested arc. A cyclically compatible triple is a directed rotation.
struct Tandem{
 int plan=0;
 long long calls=0,offered=0,passed=0,accepted=0,won=0,stepped=0;
 int list(const State&s,int g,Chronicle::Trio*opt,int tc,int layer){
  if(!plan||((plan&16)&&layer>0)||((plan&32)&&layer==0))return tc;
  ++calls;
  int x=s.p[g-1],y=s.p[g],width=plan&1?2:plan&2?6:3;
  int a=min(PREFN[x],width),b=min(nr[y],width);
  int begin=tc;
  auto add=[&](int i,int j,int k){
   if(k==i||k==j||i==j||(i<j?(k>i&&k<j):(k<j||k>i))||tc>=60)return;
   int l=min({i,j,k}),h=max({i,j,k}),m=i+j+k-l-h;
   if((plan&64)&&min(h-m,m-l)>(plan&128?6:16))return;
   if(plan&256){
    int u=s.p[l],v=s.p[m],w=s.p[m-1],z=s.p[h-1];
    if(h-m>8+min(hi[u]-l,hi[w]-m+1)||m-l>8+min(m-lo[v],h-1-lo[z]))return;
   }
   for(int j0=begin;j0<tc;j0++)if(opt[j0].i==i&&opt[j0].j==j&&opt[j0].k==k)return;
   opt[tc++]={i,j,k};
   ++offered;
  };
  for(int m=a-1;m>=0;m--){
   int j=s.pos[PREF[x*24+m]&65535];
   if(j==g)continue;
   if(!(plan&8))for(int r=b-1;r>=0;r--)add(g,j,s.pos[invQ[y][r]]+1);
   if((plan&4)&&j>0){
    int u=s.p[j-1];
    for(int r=min(width,PREFN[u])-1;r>=0;r--)add(g,j,s.pos[PREF[u*24+r]&65535]);
   }
  }
  if(plan&4)for(int m=b-1;m>=0;m--){
   int i=s.pos[invQ[y][m]]+1;
   if(i==g||i==N)continue;
   int v=s.p[i];
   for(int r=min(width,nr[v])-1;r>=0;r--)add(i,g,s.pos[invQ[v][r]]+1);
  }
  return tc;
 }
} tandem;
