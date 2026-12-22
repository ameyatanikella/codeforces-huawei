from pathlib import Path

d=Path(__file__).parent
src=(d/'reuse.cpp').read_text()
r0='''  if(from>to)return true;
  int i=from;'''
r1='''  if(from>to)return true;
  if(!total){
   // With no outstanding violations only the approached boundary
   // can create new debt. Read one slack stream instead of two.
   int shift=abs(sh);
   const int16_t* limits=sh>=0?HIK:LOK;
   if(to-from<=3){
    for(int k=from;k<=to;++k){
     int q=limits[k]+shift;
     if(q>8)return false;
     diff+=max(0,q)*weight[k];
    }
    return !reject(diff);
   }
   static const V lanes={0,1,2,3,4,5,6,7};
   V sum{},zero{};
   auto load=[](const int16_t* p){V v;memcpy(&v,p,sizeof v);return v;};
   int k=from;
   for(;k+7<=to;k+=8){
    V q=load(limits+k)+short(shift);
    V bad=q>short(8);
    if(__builtin_memcmp(&bad,&zero,sizeof bad))return false;
    q=q>zero?q:zero;
    sum+=q*load(weight+k);
   }
   if(k<=to){
    V q=load(limits+k)+short(shift);
    q&=lanes<=short(to-k);
    V bad=q>short(8);
    if(__builtin_memcmp(&bad,&zero,sizeof bad))return false;
    q=q>zero?q:zero;
    sum+=q*load(weight+k);
   }
   diff+=sum[0]+sum[1]+sum[2]+sum[3]+sum[4]+sum[5]+sum[6]+sum[7];
   return !reject(diff);
  }
  int i=from;'''
old='  if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;'
reorder='''  if(b-a<=c-b+1){
   if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;
  }else{
   if(!run(b,c,a-b,diff,reject)||!run(a,b-1,c-b+1,diff,reject))return forbidden;
  }'''
assert src.count(r0)==src.count(old)==1
for arm,s in [('onewall',src.replace(r0,r1)),('shortfirst',src.replace(old,reorder)),
              ('wallpair',src.replace(old,reorder).replace(r0,r1))]:
    (d/(arm+'.cpp')).write_text(s)
    fixed=s.replace('static double elapsed(){','static double elapsed(){static unsigned sample=0;return ++sample*.0002;')
    (d/(arm+'_fixed.cpp')).write_text(fixed)
    cpu=s.replace(' if(!CPU_BUDGET)return wall;\n double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;\n return max(cpu,wall*(4.75/4.82));',' return double(clock()-CPU_START)/CLOCKS_PER_SEC;')
    (d/(arm+'_cpu.cpp')).write_text(cpu)
