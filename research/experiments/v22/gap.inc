// For the bridge i -> j, either j -> k or k -> i is short. Its gain less
// the displaced third edge depends on the source gap, independent of the target.
static int favF[505][4],favB[505][4],radius,ratioH;
static double debtH;
static void ends(const State&s,int u){
 int i=s.pos[u];
 double scale=.001+43*s.invQG;
 auto edge=[&](int a,int b){unsigned v=sr(a,b);return int(v&131071)*.001*s.invQG-int(v>>17)*.000002;};
 for(int dir=0;dir<2;dir++){
  int *out=dir?favF[u]:favB[u];
  double key[4]={-10,-10,-10,-10};
  int n=min(radius,dir?N-i:i+1),pivot=dir?s.at(i-1):s.at(i+1);
  for(int l=1;l<=n;l++){
   int k=dir?i+l:i-l+1;
   int p=s.at(k-1),q=s.at(k);
   double v=(dir?edge(pivot,q):edge(p,pivot))-edge(p,q)-scale*debtH*l;
   if(v<=key[3])continue;
   int t=3;
   while(t>0&&v>key[t-1]){key[t]=key[t-1];out[t]=out[t-1];--t;}
   key[t]=v;out[t]=l;
  }
  for(int l=n;l<4;l++)out[l]=1;
 }
}
