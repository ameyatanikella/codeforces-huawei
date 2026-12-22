// For one requested arc, scan every position of the third cut.
// Both directions keep the order inside each of the rotated blocks.
static bool allCuts(State& s,int i,int j,Move& best,double& top,bool audit=false){
 if(i==j||i==j+1)return false;
 bool found=false;
 auto inspect=[&](int a,int b,int c,bool legal){
  Move m;
  m.a=a;m.b=b;m.c=c-1;
  if(audit&&feasibleBlock(s,m)!=legal)abort();
  if(!legal)return;
  deltaBlock(s,m);
  double score=deltaF(s,m,1);
  if(score>top)top=score,best=m,found=true;
 };
 if(i>j){
  int endingMin[505],due[505]={};
  endingMin[i]=N;
  for(int k=i-1;k>=j;--k)
   endingMin[k]=min(endingMin[k+1],k-lo[s.p[k]]);
  int limit=j,slack=N;
  for(int k=j+1;k<i;++k){
   int u=s.p[k-1];
   slack=min(slack,hi[u]-k+1);
   for(int v:succ[u])if(s.pos[v]<i)limit=max(limit,s.pos[v]);
   inspect(j,k,i,k>limit&&i-k<=slack&&k-j<=endingMin[k]);
  }
 }else{
  int left=N,right=N;
  for(int k=i;k<j;++k){
   int u=s.p[k];
   left=min(left,k-lo[u]);
   right=min(right,hi[u]-k);
  }
  bool legal=true;
  for(int k=i-1;k>=0;--k){
   int u=s.p[k];
   legal=legal&&hi[u]-k>=j-i&&i-k<=left;
   if(legal)for(int v:succ[u])if(s.pos[v]>=i&&s.pos[v]<j){legal=false;break;}
   inspect(k,i,j,legal);
   if(!legal&&!audit)break;
  }
  legal=true;
  for(int k=j+1;k<=N;++k){
   int u=s.p[k-1];
   legal=legal&&k-1-lo[u]>=j-i&&k-j<=right;
   if(legal)for(int v:pred[u])if(s.pos[v]>=i&&s.pos[v]<j){legal=false;break;}
   inspect(i,j,k,legal);
   if(!legal&&!audit)break;
  }
 }
 return found;
}

static void scanJoins(State& s,RNG& rng,double stop,bool audit=false){
 if(s.cost>B||N<2)return;
 if(audit){
  Move best;
  double top=1e-12;
  for(int i=0;i<=N;++i)for(int j=0;j<N;++j)allCuts(s,i,j,best,top,true);
 }
 vector<int> tails(N+1);
 iota(tails.begin(),tails.end(),0);
 for(bool improved=true;improved&&elapsed()<stop;){
  improved=false;
  for(int k=N;k>0;--k)swap(tails[k],tails[rng.range(k+1)]);
  for(int u:tails){
   if(elapsed()>=stop)break;
   int i=u==N?0:s.pos[u]+1;
   Move best;
   double top=1e-12;
   if(u==N){
    for(int j=1;j<N;++j)allCuts(s,i,j,best,top);
   }else{
    for(int v:preferred[u])allCuts(s,i,s.pos[v],best,top);
    // Treat the terminal as one more candidate successor.
    if(i<N)allCuts(s,i,N,best,top);
   }
   if(top>1e-12){
    applyMove(s,best);
    offerBest(s);
    improved=true;
   }
  }
 }
}
