static void checkJoins(){
 long long orders=0,up=0,changed=0,illegal=0;
 for(int z=0;z<300;z++){
  auto s=generateCase(4+randomBits.range(5),z,true);
  double pressure=.00001*(1+randomBits.range(8)),price=1.+randomBits.uni()*2;
  WindowPenalty w;
  for(int i=0;i<N;i++)w.multiplier[i]=4+randomBits.range(17);
  auto loss=[&](const vector<int>&p){
   int total=0;
   for(int i=0;i<N;i++)total+=w.multiplier[p[i]]*max({0,i-hi[p[i]],lo[p[i]]-i});
   return total;
  };
  auto update=[&](const vector<int>&p){
   return scoreF(p)-(price-1)*fullCost(p)*INV_B-pressure*loss(p);
  };
  int off=randomBits.range(8);
  bool sets[256]={true};net.n=0;
  auto start=s.p;
  for(int t=0;t<off+17;t++){
   auto p=s.p;int mask=0;
   for(int k=0;k<80;k++){
    int i=randomBits.range(N-1);
    if(!isAnc(p[i+1],p[i]))swap(p[i],p[i+1]);
   }
   assert(precedence(p));
   for(int i=0;i<N;i++){
    net.p[t][i]=p[i];mask|=1<<p[i];
    if(t>=off)sets[mask]=true;
   }
   net.n++;
  }
  vector<int> q(net.p[net.n-1],net.p[net.n-1]+N);
  s.init(q);w.init(s);w.total=loss(s.p);illegal+=w.total!=0;
  for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  double initial=update(q),maxval=initial;
  auto p=start;
  do{
   int mask=0;bool ok=true;
   for(int id:p){mask|=1<<id;if(!sets[mask]){ok=false;break;}}
   if(!ok||!precedence(p)||fullCost(p)>B)continue;
   maxval=max(maxval,update(p));orders++;
  }while(next_permutation(p.begin(),p.end()));
  net.solve(s,1.e6,off,&w,price,pressure);
  assertState(s,w);
  assert(validOrder(BEST.p)&&fullCost(BEST.p)<=B);
  assert(abs(update(s.p)-maxval)<1.e-9);
  up+=maxval>initial+1e-10;
  changed+=w.total!=loss(q);
 }
 printf("300 soft merge neighborhoods, %lld supported orders, %lld starts with penalties, %lld improvements, %lld changed penalty totals.\n",orders,illegal,up,changed);
}
