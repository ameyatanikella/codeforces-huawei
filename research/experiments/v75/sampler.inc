static void sampleAssignment(State&s,WindowPenalty&w,RNG&rng,double price,double pressure,double temp){
 static int size=atoi(envs("COUNT","32")),maxLen=atoi(envs("LEN","3"));
 static double variance=atof(envs("NOISE",".65"));
 int len=1+rng.range(maxLen),pos[128],n=0;
 bool used[505]={};
 for(int i=0;i<size*4&&n<size;i++){
  int k=rng.range(N-len+1);
  if(BADN&&rng.range(2))k=clamp(s.pos[BADA[rng.range(BADN)]]+rng.range(2)*(len+1)-len+1,0,N-len);
  bool ok=true;
  for(int j=k;j<k+len;j++)if(used[j])ok=false;
  if(!ok)continue;
  for(int j=max(k-1,0);j<=min(k+len,N-1);j++)used[j]=true;
  pos[n++]=k;
 }
 if(n<3)return;
 static vector<double>mat;
 mat.assign(n*n,-1e6);
 auto arc=[&](int x,int y){return sv(x,y)*s.invQG-.002*rv(x,y);};
 for(int i=0;i<n;i++){
  int a=pos[i],lo0=0,hi0=N-len;
  ll o=s.PO[a+len]-s.PO[a],p=s.PP[a+len]-s.PP[a];
  for(int k=0;k<len;k++){
   int u=s.p[a+k];lo0=max(lo0,lo[u]-k-8);hi0=min(hi0,hi[u]-k+8);
   for(int v:pred[u])if(s.pos[v]<a)lo0=max(lo0,s.pos[v]+1);
   for(int v:succ[u])if(s.pos[v]>=a+len)hi0=min(hi0,s.pos[v]-len);
  }
  for(int j=0;j<n;j++){
   int b=pos[j];if(i!=j&&(b<lo0||b>hi0))continue;
   int penalty=0;
   for(int k=0;k<len;k++){
    int u=s.p[a+k];penalty+=w.multiplier[u]*WindowPenalty::distance(u,b+k);
   }
   ll dc=(s.PO[b]-s.PO[a])*p+(s.PP[a+len]-s.PP[b+len])*o;
   mat[i*n+j]=arc(s.at(b-1),s.p[a])+arc(s.p[a+len-1],s.at(b+len))-pressure*penalty-price*dc*INV_B+temp*variance*shock[rng.next()&65535];
  }
 }
 auto m=assignment(mat,n,-1);
 auto p=s.p;
 int count=0;
 for(int j=0;j<n;j++)if(m[j+1]!=j+1){
  ++count;
  copy_n(s.p.data()+pos[m[j+1]-1],len,p.data()+pos[j]);
 }
 if(!count)return;
 State q;q.init(p);if(q.cost>B)return;
 int penalty=0;
 for(int i=0;i<N;i++){
  int u=p[i];
  for(int v:succ[u])if(q.pos[v]<=i)return;
  penalty+=w.multiplier[u]*WindowPenalty::distance(u,i);
 }
 if(q.F()-s.F()-(price-1)*(q.cost-s.cost)*INV_B-pressure*(penalty-w.total)+temp*coins[rng.next()&4095]<=0)return;
 s=std::move(q);w.init(s);w.total=penalty;
 for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
 if(!penalty)offerBest(s);
}
