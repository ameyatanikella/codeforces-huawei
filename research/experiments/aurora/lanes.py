# Each valid distance is at most 8, with weight at most 20. Unused
# lanes have zero distance. All products fit into signed halfwords.
a=s.index('  for(int j0=from;j0<=to;j0+=16){')
b=s.index('  return true;',a)
s=s[:a]+'''  using V=short __attribute__((vector_size(16)));
  const V lanes={0,1,2,3,4,5,6,7},zero={};
  if(from==to){
   int x=max(0,max(LOK[from]-sh,HIK[from]+sh));
   if(x>8)return false;
   diff+=x*weight[from];return !reject(diff);
  }
  for(int j=from;j<=to;j+=8){
   auto get=[j](const short*p){V x;memcpy(&x,p+j,sizeof x);return x;};
   V l=get(LOK)-short(sh),h=get(HIK)+short(sh);
   V x=l>h?l:h;
   x=(x>zero)?x:zero;
   if(j+7>to)x&=lanes<=short(to-j);
   V y=x*get(weight);
   int sum=0,mx=0;
   for(int i=0;i<8;i++)sum+=y[i],mx=max(mx,int(x[i]));
   if(mx>8)return false;
   diff+=sum;
   if(reject(diff))return false;
  }
'''+s[b:]
change('int16_t LOK[528],HIK[528],weight[528];','int16_t LOK[528]={},HIK[528]={},weight[528]={};')
