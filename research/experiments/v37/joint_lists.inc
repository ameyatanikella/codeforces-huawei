// Rank both sets of neighbors under a single shared predecessor set.
// Only candidates inside a certified upper bound pay the O(N) charge.
struct ContactList{
 double extra[505][505]={};
 double increment(int u,int v){
  double &z=extra[u][v];
  if(!z)z=1.e-18+max(0.,combineFee.taxAt(u,v)-tax[u][v]);
  return z;
 }
 vector<int> best(int a,bool reverse,int count,double beta){
  vector<int> ids;
  double key[505];
  for(int b=0;b<N;b++){
   double v=reverse?weight[b][a]:weight[a][b];
   if(v<-1.e6)continue;
   key[b]=v-alpha*(reverse?res[b]:bid[b]);
   ids.push_back(b);
  }
  auto cmp=[&](int x,int y){return key[x]>key[y]||(key[x]==key[y]&&x<y);};
  int n=ids.size(),k=min(count,n);
  if(!k)return ids;
  partial_sort(ids.begin(),ids.begin()+k,ids.end(),cmp);
  if(beta>0){
   // The weakest of the first k after exact repricing is a lower
   // bound on the eventual cutoff. All unseen corrections are losses.
   auto charge=[&](int b){
    key[b]-=beta*(reverse?increment(b,a):increment(a,b));
   };
   double low=1.e60;
   for(int i=0;i<k;i++){int b=ids[i];charge(b);low=min(low,key[b]);}
   for(int i=k;i<n;i++){
    int b=ids[i];
    if(key[b]>=low)charge(b);
   }
   partial_sort(ids.begin(),ids.begin()+k,ids.end(),cmp);
  }
  ids.resize(k);return ids;
 }
} contacts;
