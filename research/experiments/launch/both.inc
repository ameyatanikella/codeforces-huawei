// Grow a prefix and a suffix around the remaining interval. Each end charges
// exactly the avoidable pairwise token bill fixed by its choice of the next job.
struct Ends{
 double bill[505][505],early[505],late[505],unit;

 void setup(){
  unit=.001+38./QG_EST;
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   bool known=hi[i]<=lo[j]||hi[j]<=lo[i]||isAnc(i,j)||isAnc(j,i);
   double d=known?0.:max(0LL,O[i]*PIN[j]-O[j]*PIN[i])*INV_B/unit;
   bill[i][j]=d;early[i]+=d;late[j]+=d;
  }
 }
 vector<int> schedule(RNG&r,int turn){
  int L=0,R=N-1;vector<int>order(N,-1);
  int end[505]={},start[505]={},in[505],out[505],ids[505],m=N;
  double left[505],right[505];
  for(int i=0;i<N;i++){
   end[hi[i]]++;start[lo[i]]++;in[i]=pred[i].size();out[i]=succ[i].size();ids[i]=i;
   left[i]=early[i];right[i]=late[i];
  }
  double cost=turn==0?1.2:turn==1?2.5:.66+1.16*r.uni();
  double noise=turn<2?0.:.08*r.uni();
  double decay=turn<2?1.:.3+r.uni();
  while(m){
   int tight=L,count=0;
   while(tight<R&&(count+=end[tight])<tight-L+1)tight++;
   int loose=R;count=0;
   while(loose>L&&(count+=start[loose])<R-loose+1)loose--;
   double first[2]={-1.e80,-1.e80},second[2]={-1.e80,-1.e80};
   int ix[2]={-1,-1};
   int l=L?order[L-1]:-1,h=R+1<N?order[R+1]:-1;
   auto consider=[&](int t,int i,double key){
    if(key>first[t])second[t]=first[t],first[t]=key,ix[t]=i;
    else second[t]=max(second[t],key);
   };
   for(int j=0;j<m;j++){
    int i=ids[j];
    if(!in[i]&&lo[i]<=L&&(tight==R||hi[i]<=tight)){
     double a=l<0?0.:sv(l,i)/QG_EST-.002*rv(l,i)-res[l];
     double key=(a-bid[i])/unit-cost*left[i]+.17/(1+hi[i]-L);
     if(noise)key+=noise*r.uni();
     consider(0,j,key);
    }
    if(!out[i]&&hi[i]>=R&&(loose==L||lo[i]>=loose)){
     double b=h<0?0.:sv(i,h)/QG_EST-.002*rv(i,h)-bid[h];
     double key=(b-res[i])/unit-cost*right[i]+.17/(1+R-lo[i]);
     if(noise)key+=noise*r.uni();
     consider(1,j,key);
    }
   }
   auto key=[&](int k){return first[k]+decay*min(.32,first[k]-second[k]);};
   int side=ix[0]<0?1:ix[1]<0?0:turn%4==0?(L<=N-1-R?0:1):key(1)>key(0);
   int j=ix[side];if(j<0)return {};
   int u=ids[j];order[side?R--:L++]=u;ids[j]=ids[--m];
   --end[hi[u]];--start[lo[u]];
   for(int v:succ[u])--in[v];
   for(int v:pred[u])--out[v];
   for(int k=0;k<m;k++){
    int v=ids[k];left[v]-=bill[v][u];right[v]-=bill[u][v];
   }
  }
  return order;
 }
} twingrow;
