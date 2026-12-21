from common import *
def batch(s):
 s=sub(s,'LOK[528],HIK[528],weight[528];','LOK[528]{},HIK[528]{},weight[528]{};')
 x=s.index('  for(int j0=from;j0<=to;j0+=16){')
 y=s.index('  return true;',x)
 return s[:x]+'''  typedef int16_t V __attribute__((vector_size(16)));
  const V lanes={0,1,2,3,4,5,6,7};
  const V zeros={};
  auto load=[](const int16_t*p){V v;memcpy(&v,p,16);return v;};
  if(from==to){
   int z=max(0,max(LOK[from]-sh,HIK[from]+sh));
   diff+=z*weight[from];
   return z<=8&&!reject(diff);
  }
  for(int j=from;j<=to;j+=8){
   V l=load(LOK+j)-short(sh),h=load(HIK+j)+short(sh);
   V u=(l>h?l:h);
   u=(u>zeros?u:zeros)&(lanes<=short(to-j));
   V large=u>short(8);
   uint64_t bits[2];memcpy(bits,&large,16);
   if(bits[0]|bits[1])return false;
   V a=u*load(weight+j);
   diff+=a[0]+a[1]+a[2]+a[3]+a[4]+a[5]+a[6]+a[7];
   if(reject(diff))return false;
  }
'''+s[y:]
if __name__=='__main__':write('batch',counts(batch(base())))
