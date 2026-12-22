 bool legal(){
  ++epoch;
  auto&p=s->p;
  auto place=[&](int k,int t){int a=p[k];permutation[t]=a;seen[a]=epoch;pos[a]=t;};
  for(int t=0;t<size;t++){
   int b=order[t],d=dest[t],a=order[(t?t:size)-1];
   for(int j=0;j<len;j++)place(a+j,d+j);
   if(d<b)for(int h=d;h<b;h++)place(h,h+len);
   if(d>b)for(int h=b+len;h<d+len;h++)place(h,h-len);
  }
  auto at=[&](int v){return seen[v]==epoch?pos[v]:s->pos[v];};
  for(int i=0;i<size;i++)for(int j=min(order[i],dest[i]);j<max(order[i],dest[i])+len;j++){
   int a=p[j];
   for(int u:pred[a])if(at(u)>=pos[a])return false;
   for(int v:succ[a])if(at(v)<=pos[a])return false;
  }
  return true;
 }
 void transfer(vector<int>&p)const{
  for(int t=0;t<size;t++){
   int a=min(order[t],dest[t]),b=max(order[t],dest[t])+len;
   copy(permutation+a,permutation+b,p.begin()+a);
  }
 }
 bool seal(const Sum&sum,int d){
  Sum t=sum;
  if(!available(order[0],d,1)||!assign(t,order[size-1],order[0],d))return false;
  dest[0]=d;
