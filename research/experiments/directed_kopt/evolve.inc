 // A donor permutation induces a permutation of cuts. Enumerate disjoint
 // alternating cycles in Gray order and contiguous subpaths of long cycles.
 int evolveMode=0;
 template<class U>bool cross(const U&p,double stop){
  int mate[L],orbit[L],offset[L+1],n=0,m=0;
  int prev=N;
  for(int j=0;j<=N;j++){
   int v=j==N?N:p[j];mate[c.tail(prev)]=c.head(v);prev=v;
  }
  for(int i=0;i<=N;i++)if(mate[i]!=i){
   int u=i;offset[m++]=n;
   do{orbit[n++]=u;int v=mate[u];mate[u]=u;u=v;}while(u!=i);
  }
  offset[m]=n;
  if(!n)return false;
  auto flip=[&](int i,bool add){
   int l=offset[i],r=offset[i+1]-1;
   if(add)for(int k=l;k<r;k++)c.toggle(orbit[k],orbit[k+1]);
   else for(int k=r-1;k>=l;k--)c.toggle(orbit[k],orbit[k+1]);
  };
  auto finish=[&](int maxParts,int code){
   ++stats.elite;
   if(!maxParts){test(code);return;}
   int parts=label();
   if(parts==1)test(code);
   else if(parts<=maxParts){
    ++stats.multi;patch(parts,parts>2?1:6,3);
   }
  };
  if(evolveMode&1){
   int ids[L];iota(ids,ids+m,0);
   // Put short cycles in the most frequently changed positions.
   sort(ids,ids+m,[&](int i,int j){return offset[i+1]-offset[i]<offset[j+1]-offset[j];});
   if(m>9){
    for(int k=0;k<9;k++)swap(ids[k],ids[k+gen->range(m-k)]);
   }
   int state=0;
   for(int x=1;x<(1<<min(m,9));x++){
    int bit=__builtin_ctz(x);state^=1<<bit;
    flip(ids[bit],(state>>bit)&1);
    finish(evolveMode&4?3:0,1);
    if((x&31)==0&&elapsed()>stop)break;
   }
   while(state){int bit=__builtin_ctz(state);flip(ids[bit],false);state&=state-1;}
  }
  if(evolveMode&2)for(int j=0;j<m;j++){
   int a=offset[j],d=offset[j+1]-a;
   if(d<=2)continue;
   for(int h=0;h<d;h++){
    if(elapsed()>stop)return !proposed.empty();
    int count=min(d-1,evolveMode&8?100:25);
    auto x=[&](int t){return orbit[a+((h+t)%d)];};
    for(int t=1;t<=count;t++){
     c.toggle(x(t-1),x(t));
     if(t>=2&&!(t&1))finish(0,0);
     if((evolveMode&16)&&(t&1)&&raw()>-.5)finish(2,0);
    }
    for(int t=count;t>=1;--t)c.toggle(x(t-1),x(t));
   }
  }
  return !proposed.empty();
 }
};
