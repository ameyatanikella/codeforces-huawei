 // The long part of a rotation is usually shifted only one to four
 // slots. Check eight positions in signed 16-bit lanes. First check
 // the upper bound on displacement, then the weighted charge. When
 // no debt is incurred there is no need for a horizontal sum.
 using V=short __attribute__((vector_size(16)));
 template<class Reject>bool packed(int from,int to,int sh,int&diff,Reject&reject)const{
  int i=from;
  if(to-i<3&&!(fastwindow&1)){
   for(int j=from;j<=to;j++){
    int d=max(LOK[j]-sh,HIK[j]+sh);
    if(d>8)return false;
    if(d>0)diff+=d*weight[j];
   }
   return !reject(diff);
  }
  static const V id={0,1,2,3,4,5,6,7};
  V sum{},zero{};
  auto load=[](const int16_t*p){V v;memcpy(&v,p,sizeof v);return v;};
  for(;i<=to;i+=8){
   V x=load(LOK+i)-short(sh),y=load(HIK+i)+short(sh);
   V d=x>y?x:y;
   d=d>zero?d:zero;
   if(i+7>to)d&=id<=short(to-i);
   if(!(fastwindow&2)&&!memcmp(&d,&zero,sizeof d))continue;
   V stop=d>short(8);
   if(memcmp(&stop,&zero,sizeof stop))return false;
   sum+=d*load(weight+i);
   if(!(fastwindow&4)){
    diff+=sum[0]+sum[1]+sum[2]+sum[3]+sum[4]+sum[5]+sum[6]+sum[7];
    sum=zero;
    if(reject(diff))return false;
   }
  }
  if(fastwindow&4)diff+=sum[0]+sum[1]+sum[2]+sum[3]+sum[4]+sum[5]+sum[6]+sum[7];
  return !reject(diff);
 }
 template<class Reject>bool run(int from,int to,int sh,int&diff,Reject&reject)const{
  if(from>to)return true;
  if(fastwindow&8)return normal(from,to,sh,diff,reject);
  if(fastwindow&32768){
   int z=diff;bool a=packed(from,to,sh,diff,reject),b=normal(from,to,sh,z,reject);
   ++winChecks;
   if(a!=b||(a&&diff!=z))abort();
   return a;
  }
  return packed(from,to,sh,diff,reject);
 }
