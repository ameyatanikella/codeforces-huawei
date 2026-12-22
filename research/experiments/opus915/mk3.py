# mk3.py SRC OUT flags : second round of throughput work
from pathlib import Path
import sys
s=Path(sys.argv[1]).read_text();F=set(sys.argv[3].split(','))
def R(a,b,n=1):
    global s
    c=s.count(a);assert c==n,(c,a[:90]);s=s.replace(a,b)
if 'early' in F:
    a=s.index(' int charge(int a,int b,int e)const{');b=s.index(' using V=short __attribute__((__vector_size__(16)));',a)
    s=s[:a]+''' int charge(int a,int b,int e)const{
  static const VH id={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
  // A run that lies wholly inside a block and holds one slot beyond the limit
  // settles the answer without a scan.
  unsigned flag[2][2]={};
  for(int r=0;r<2;r++){
   const short sh=r?a-b:e-b,from=r?b:a,to=r?e:b,g0=from>>4,g1=(to-1)>>4,i0=(from+15)>>4,i1=to>>4;
   for(int h=g0>>4;h<=g1>>4;h++){
    VH x=((const VH*)topL)[h]-sh,y=((const VH*)topH)[h]+sh;x=x>y?x:y;const VH q=id+short(h*16);
    if(!none((x>8)&(q>=i0)&(q<i1)))return forbidden;
    flag[r][h]=halves((x>0)&(q>=g0)&(q<=g1));
   }
  }
  if(!(flag[0][0]|flag[0][1]|flag[1][0]|flag[1][1]))return 0;
  VH sum{},bad{};
  for(int r=0;r<2;r++){
   const short sh=r?a-b:e-b,from=r?b:a,to=r?e:b;
   for(int h=0;h<2;h++)for(unsigned f=flag[r][h];f;f&=f-1,f&=f-1){
     const int g=h*16+(__builtin_ctz(f)>>1);const VH k=id+short(g*16);
     VH u=((const VH*)LOK)[g]-sh,v=((const VH*)HIK)[g]+sh;u=u>v?u:v;
     u=(u>0)&(k>=from)&(k<to)?u:(VH){};
     bad|=u>8;sum+=u*((const VH*)weight)[g];
   }
  }
  if(!none(bad))return forbidden;
  VI t=((VI)sum<<16>>16)+((VI)sum>>16);
  return t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];
 }
'''+s[b:]
if 'pack' in F:
    # drop candidates that already fail on geometry or at a block edge before the arc lookups
    a=s.index('  for(int t=0;t<ns;t+=8){\n   const VI I=');b=s.index('   const VI x1=ahead(I)',a)
    s=s[:a]+'''  {int live=0;
   for(int t=0;t<ns;t+=8){
    const VI I=*(VI*)(ci+t),J=*(VI*)(cj+t),K=*(VI*)(ck+t),lo2=I<J?I:J,hi2=I+J-lo2,L=lo2<K?lo2:K,D=hi2>K?hi2:K,C=I+J+K-L-D;
    VI ok=(K!=lo2)&(K!=hi2)&~((L==m.a)&(D==m.c+1)&(C==cuts[1]));
    if(!w.freeAll)ok&=(gather2(w.HIK,L)+D-C<=8)&(gather2(w.LOK,C)+C-L<=8);
    for(unsigned f=lanes(ok);f;f&=f-1){const int q=t+__builtin_ctz(f);const int x=ci[q],y=cj[q],z=ck[q];ci[live]=x;cj[live]=y;ck[live++]=z;}
   }
   ns=live;for(int t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;
  }
  for(int t=0;t<ns;t+=8){
   const VI I=*(VI*)(ci+t),J=*(VI*)(cj+t),K=*(VI*)(ck+t),lo2=I<J?I:J,hi2=I+J-lo2,L=lo2<K?lo2:K,D=hi2>K?hi2:K,ok=K!=lo2;
'''+s[b:]
Path(sys.argv[2]).write_text(s)
