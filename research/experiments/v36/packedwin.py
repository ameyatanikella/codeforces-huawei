exec(open('shrinkwin.py').read())
# Iterate 8 at a time, ignore empty last lanes. For zero/partial tail, read only assigned elements.
rep(' alignas(32) int16_t LOK[528],HIK[528],weight[528];',' alignas(32) int16_t LOK[528]={},HIK[528]={},weight[528]={};')
cut('  for(int j0=from;j0<=to;j0+=16){','  return true;\n }\n template<class Reject>int delta','''  for(int j0=from;j0<=to;j0+=8){
   int16_t mx=0;int sum=0;
   for(int j=j0;j<j0+8;++j){
    int16_t d=j>to?0:max(0,max(LOK[j]-sh,HIK[j]+sh));
    mx=max(mx,d);
    sum+=d*weight[j];
   }
   if(mx>8)return false;
   diff+=sum;if(reject(diff))return false;
  }
''')
