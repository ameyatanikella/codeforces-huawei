// The reversed representation has exactly the same cost, expected benefit,
// risk and penalties. Only the direction of the proposal lists changes.
struct Mirror{
 vector<int> options,lengths;
 vector<vector<int>> lists;
 int inverse[505][12]={},deg[505]={};
 int turns=atoi(envs("TURNS","5")),early=atoi(envs("BEFORE","0"));
 double begin=atof(envs("FROM",".1")),until=atof(envs("UNTIL",".962"));
 int lag=atoi(envs("FREEZE","0")),ticks=0;
 bool target(double phase){
  if(!turns||phase<begin||phase>=until)return false;
  if(lag){
   if(flow.nov<.09&&++ticks>=lag)ticks=0,early^=1;
   return early;
  }
  return (int((phase-begin)*turns/(until-begin))^early)&1;
 }
 static void invert(State&t){
  if(t.p.empty())return;
  reverse(t.p.begin(),t.p.end());
  t.rebuild(0,N-1);
 }
 void flip(State&s,State&peak,WindowPenalty&w,int *hist,int sh){
  reflected=!reflected;
  pred.swap(succ);ANC_BS.swap(DESC_BS);
  for(int i=0;i<N;i++){
   constantBill+=(L0-POUT[i])*(PIN[i]-O[i]);
   swap(O[i],PIN[i]);swap(lo[i],hi[i]);lo[i]=N-1-lo[i];hi[i]=N-1-hi[i];
   data0[i]={int(O[i]),int(PIN[i]),int16_t(lo[i]),int16_t(hi[i])};
   swap(res[i],bid[i]);swap(nr[i],deg[i]);swap(invQ[i],inverse[i]);
   for(int j=0;j<i;j++){
    swap(SR[i*N+j],SR[j*N+i]);swap(merit[i][j],merit[j][i]);
    swap(tax[i][j],tax[j][i]);swap(junction[i][j],junction[j][i]);
    swap(dead[i][j],dead[j][i]);swap(weight[i][j],weight[j][i]);
   }
  }
  preferred.swap(lists);PREF.swap(options);PREFN.swap(lengths);
  if(preferred.empty()){makeCandidates();prepareIncoming();}
  invert(s);invert(peak);invert(BEST);
  w.init(s);w.prefix[0]=0;
  for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  w.total=w.prefix[N];
  // Invert each recorded path, including the missing successor at its end.
  int tmp[505];
  for(int b=-1;b<recent.count;b++){
   fill_n(tmp,N,-1);
   for(int a=0;a<N;a++){
    int t=b<0?hist[a]:recent.next[a][b];
    if(t>=0)tmp[t]=a;
   }
   for(int a=0;a<N;a++)(b<0?hist[a]:recent.next[a][b])=tmp[a];
  }
  for(int k=0;k<N;k++){
   int a=s.p[k],b=s.at(k+1),f=0;
   if(b>=0)for(int j=0;j<recent.count;j++)f+=recent.next[a][j]==b;
   trust[a]=f;
  }
  for(int a=0;a<N;a++){
   rerank(s,a);fillQ(a,sh);pairCuts(s,a);
  }
 }
} mirror;
