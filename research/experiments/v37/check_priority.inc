int main(){
 T_START=chrono::steady_clock::now();
 long long lists=0,cells=0,walks=0,flips=0,straight=0,wrong=0;
 for(int n:{2,5,27,63,146,497,500})for(int x=0;x<10;x++){
  State s=generateCase(n,x,false);
  auto &a=focus;a=Focus{};a.tau=.21*x;a.start=.5;
  for(int j=0;j<n;j++)BESTV[j]=randomBits.uni();
  auto merit=[&](int u){int v=s.at(s.pos[u]+1);assert(v>=0);
    double f=sv(u,v)*s.invQG-.002*rv(u,v);
    return make_pair(f-max(f,BESTV[u])-gammaX*bid[v],u);
  };
  refreshBad(s,0);assert(BADN==max(1,n/10));
  refreshBad(s,.75);assert(BADN==4096);
  vector<pair<double,int>> pairs;
  for(int j=0;j<n-1;j++)pairs.push_back(merit(j));
  sort(pairs.begin(),pairs.end());
  vector<long double> sums;long double total=0;
  for(int i=1;i<n;i++){total+=powl(i,-a.tau);sums.push_back(total);}
  int r=0;
  for(int i=0;i<BADN;i++){
   while(r<n-2&&sums[r]/total<(i+.5L)/4096)r++;
   // Exact ties can go either way at floating point precision.
   if(r!=a.slot[i])assert(fabsl(sums[min(r,a.slot[i])]/total-(i+.5L)/4096)<1.e-12L);
   assert(pairs[a.slot[i]].second==BADA[i]);cells++;
  }
  lists++;
  for(int test=0;test<6500;test++){
   uint64_t z=randomBits.next();a.travel=test%9;a.kind=test/9%4;a.scale=(1<<(test/36%4))-1;
   if(test%4==0){shuffle(s.p.begin(),s.p.end(),shuffler);s.init(s.p);}
   int before=a.anchor,dir=a.sign;
   int diff=before==-1?0:s.at(s.pos[before]+1)!=a.next;
   int answer=a.choose(s,z);assert(answer>=0&&answer<n);walks++;
   int def=BADA[((z>>16&65535)*BADN)>>16];
   if(!a.travel||before<0||int(z>>2&7)>=a.travel)assert(answer==def);
   else if(a.kind==1){
    int newSign=diff?dir:-dir;
    int k=1+int(z>>6&a.scale),pos=s.pos[before],exp=pos+k*newSign;
    if(exp<0||exp>=n-1)newSign=-newSign,exp=pos+k*newSign;
    int target=exp<0||exp>=n-1?def:s.p[exp];
    assert(answer==target&&a.sign==newSign);
    diff?straight++:flips++;
   }
  }
 }
 printf("Verified %lld rank lists, %lld sample cells, %lld walk steps including %lld continuation and %lld reversal tests.\n",lists,cells,walks,straight,flips);
}
