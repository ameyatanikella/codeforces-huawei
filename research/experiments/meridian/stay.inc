// Capture the estimated weakness of *installed* links at multiple
// annealing temperatures. The collector alone receives teacher paths.
struct StaySample{
 using Row=array<float,40>;
 int k=0,times=0,next[6][2][505],owner[6][505],mate[6][505];
 Row bag[6][505];
 void read(){
  k=readInt();if(k>5||k<1)abort();
  for(int n=0;n<=k;n++){
   int last=-1;
   for(int t=0;t<N;t++){
    int u=readInt()-1;
    if(u<0||u>=N)abort();
    if(last<0)next[n][1][u]=-1;
    else next[n][0][last]=u,next[n][1][u]=last;
    last=u;
   }
   next[n][0][last]=-1;
  }
 }
 void save(const State&s,WindowPenalty&w,double frac,double invT){
  if(times>=5||frac<.148+.185*times)return;
  int t=times++;
  auto&lm=linkmap;lm.prep(s);
  for(int j=1;j<N;j++){
   int u=s.p[j-1],v=s.p[j];
   Row&x=bag[t][j];
   owner[t][j]=mirrored?v:u;mate[t][j]=mirrored?u:v;
   double rec=lm.rec,z=(sv(u,v)*s.invQG-.002*rv(u,v))*rec,g=z-(res[u]+bid[v])*rec;
   double old=(purse.bas[u]+purse.bb[v])*rec;
   int a=lm.lo1[u],b=lm.hi1[u],c=lm.lo1[v],d=lm.hi1[v];
   double q=1.6,qu=0,qv=0;
   for(int h=0;h<lm.W;h++){
    q=min(q,double(lm.price[u][h]+lm.price[v][h]));
    if(h==int((j-1)*lm.W/N))qu=lm.price[u][h];
    if(h==int(j*lm.W/N))qv=lm.price[v][h];
   }
   double cnt=0,occ=0;
   for(int z=0;z<recent.count;z++)if(recent.next[u][z]==v)cnt++,occ+=z>=12;
   x[0]=clamp(g,-1.,1.);x[1]=z;x[2]=min(1.,rec*tax[u][v]);
   x[3]=max(0.,g);x[4]=relief.strength?relief.rebate[u][v]*rec:0.;
   x[5]=cnt/max(1,recent.count);x[6]=occ/max(1,recent.count-12);
   x[7]=next[0][mirrored][u]==v;
   x[8]=max(0,min(b+1,d)-max(a+1,c))/double(N);
   x[9]=lm.row[u].margin(g,v);x[10]=lm.col[v].margin(g,u);
   x[11]=min(x[9],x[10]);x[12]=max(x[9],x[10]);
   x[13]=(z-max(z,BESTV[u]*rec)-gammaX*bid[v]*rec);
   x[14]=z-old;x[15]=old-(res[u]+bid[v])*rec;
   x[16]=min(1.,qu);x[17]=min(1.,qv);x[18]=q;x[19]=min(q,.2);
   x[20]=min(.4,abs(double(O[u]*PIN[v]-PIN[u]*O[v]))*INV_B*rec);
   x[21]=clamp(double(O[u]*PIN[v]-PIN[u]*O[v])*INV_B*rec,-.15,.15);
   x[22]=min(2.,double(w.distance(u,j-1)+w.distance(v,j)));
   x[23]=weight[u][v]<-10.;x[24]=min(1.,rec/invT);
   x[25]=s.cost*INV_B;x[26]=min(.18f,max(0.f,x[9]))+min(.18f,max(0.f,x[10]));
   x[27]=fabs(x[16]-x[17]);x[28]=isAnc(v,u);
   x[29]=min(float(j),float(N-j))/N;x[30]=rv(u,v);
   x[31]=frac;x[32]=x[5]*frac;x[33]=frac*x[0];
   x[34]=min(.05f,max(0.f,x[14]));x[35]=max(0.f,x[14]);
   double y=0;
   for(int z=1;z<=k;z++)y+=next[z][mirrored][u]==v;
   x[36]=y/k;x[37]=1.;
  }
 }
 void finish(const vector<int>&p){
  int pos[505];for(int i=0;i<N;i++)pos[p[i]]=mirrored?N-1-i:i;
  for(int t=0;t<times;t++)for(int j=1;j<N;j++){
   Row&x=bag[t][j];x[38]=pos[owner[t][j]]+1==pos[mate[t][j]];
   x[39]=j;
   fwrite(x.data(),sizeof(float),40,stderr);
  }
 }
} teacher;
