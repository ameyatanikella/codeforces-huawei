# mkfast.py SRC OUT [flags] : hierarchical window charge + ranked verification on top of mkopt output
from pathlib import Path
import sys
s=Path(sys.argv[1]).read_text();F=set(sys.argv[3].split(',')) if len(sys.argv)>3 else {'charge','rank'}
def R(a,b,n=1):
    global s
    c=s.count(a);assert c==n,(c,a[:90]);s=s.replace(a,b)
R('AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}\n','''AI void ftz(){__builtin_ia32_ldmxcsr(0x9fc0);}
AI unsigned halves(VH x_){return __builtin_ia32_pmovmskb256((VC)x_);}
AI int peak16(VH x_){VS a_=__builtin_shufflevector(x_,x_,0,1,2,3,4,5,6,7),b_=__builtin_shufflevector(x_,x_,8,9,10,11,12,13,14,15);a_=a_>b_?a_:b_;return 32767-(unsigned short)((VS)__builtin_ia32_phminposuw128(32767-a_))[0];}
''')
R('AI void ftz(){}\n','''AI void ftz(){}
AI unsigned halves(VH x_){unsigned r_=0;for(int l_=0;l_<16;l_++)r_|=(x_[l_]?3u:0u)<<2*l_;return r_;}
AI int peak16(VH x_){int r_=x_[0];for(int l_=1;l_<16;l_++)r_=x_[l_]>r_?x_[l_]:r_;return r_;}
''')
R('typedef short VS __attribute__((vector_size(16)));','typedef char VC __attribute__((vector_size(32)));\ntypedef short VS __attribute__((vector_size(16)));')
if 'charge' in F:
    R(' alignas(32) int16_t LOK[528]{},HIK[528]{},weight[528]{};\n',''' alignas(32) int16_t LOK[528]{},HIK[528]{},weight[528]{},topL[32],topH[32];
 // Largest violation slack in each run of sixteen slots.
 void tops(int a,int e){
  for(int g=a>>4;g<=(e-1)>>4;g++)topL[g]=peak16(*(const VH*)(LOK+16*g)),topH[g]=peak16(*(const VH*)(HIK+16*g));
 }
''')
    R('''  for(int k=0;k<N;++k)refresh(s,k);
 }
''','''  for(int k=0;k<N;++k)refresh(s,k);
  for(int k=N;k<528;k++)LOK[k]=HIK[k]=-9999;
  for(int g=0;g<32;g++)topL[g]=topH[g]=-9999;
  tops(0,N);
 }
''')
    a=s.index(' int charge(int a,int b,int e)const{');b=s.index(' using V=short __attribute__((__vector_size__(16)));',a)
    s=s[:a]+''' int charge(int a,int b,int e)const{
  static const VH id={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
  VH sum{},bad{};
  for(int r=0;r<2;r++){
   const short sh=r?a-b:e-b;const int from=r?b:a,to=r?e:b;const short g0=from>>4,g1=(to-1)>>4;
   for(int h=g0>>4;h<=g1>>4;h++){
    const VH x=((const VH*)topL)[h]-sh,y=((const VH*)topH)[h]+sh,q=id+short(h*16);
    for(unsigned f=halves(((x>0)|(y>0))&(q>=g0)&(q<=g1));f;f&=f-1,f&=f-1){
     const int g=h*16+(__builtin_ctz(f)>>1);const VH k=id+short(g*16);
     VH u=((const VH*)LOK)[g]-sh,v=((const VH*)HIK)[g]+sh;u=u>v?u:v;
     u=(u>0)&(k>=short(from))&(k<short(to))?u:(VH){};
     bad|=u>8;sum+=u*((const VH*)weight)[g];
    }
   }
   if(!none(bad))return forbidden;
  }
  if(none(sum))return 0;
  VI t=((VI)sum<<16>>16)+((VI)sum>>16);
  return t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];
 }
'''+s[b:]
    R('''  else for(int k=a;k<=c;++k)refresh(s,k);
''','''  else for(int k=a;k<=c;++k)refresh(s,k);
  tops(a,c+1);
''')
    R(''' int was=w.total;
 w.total+=diff;
 if(was||w.total){
  int start''',''' w.tops(a,e);
 int was=w.total;
 w.total+=diff;
 if(was||w.total){
  int start''')
if 'rank' in F:
    # second 16-bit half of each arc entry: price of freeing both of its ends
    R('alignas(32) static int16_t dues[505][512];static float dueUnit;','alignas(32) static int dues[505][512];static float dueUnit;')
    R('const uint32_t*q=junction[i];int16_t*o=dues[i];','const uint32_t*q=junction[i];int*o=dues[i];const float rs=res[i]*es;')
    R('o[j]=short(int(v+st*z+4e4f+.5f)-40000);}','float k=min(32000.f,max(0.f,rs+float(bid[j])*float(es)-v));o[j]=(int(v+st*z+4e4f+.5f)-40000&65535)|int(k)<<16;}')
    R('lw[u]=dues[u][v];','lw[u]=int16_t(dues[u][v]);')
    R('const int*lk=s.lw;const int16_t*jn=dues[0];','const int*lk=s.lw,*jn=dues[0];const float cw=depth?weightR*sf:0,cc=ceiling;')
    R('   const VI f=gather2(jn,(x1<<9)+y2)+gather2(jn,(x2<<9)+y3)+gather2(jn,(x3<<9)+y1)-gather4(lk,x1)-gather4(lk,x2)-gather4(lk,x3);\n','''   const VI f1=gather4(jn,(x1<<9)+y2),f2=gather4(jn,(x2<<9)+y3),f3=gather4(jn,(x3<<9)+y1);
   const VI f=(f1<<16>>16)+(f2<<16>>16)+(f3<<16>>16)-gather4(lk,x1)-gather4(lk,x2)-gather4(lk,x3);
   VI o=f1>f2?f1:f2;o=o>f3?o:f3;VF cr=cvt(o>>16)*cw;*(VF*)(lure+t)=cr<cc?cr:(VF){}+cc;
''')
    R('alignas(32) static float score[136];','alignas(32) static float score[136],lure[136];')
    a=s.index('  for(int t=0;t<ns;t+=8){\n   for(unsigned f=pass[t>>3];f;f&=f-1){');b=s.index('  if(more.b){\n   Reply::Trial way',a)
    s=s[:a]+'''  // Settle the window charge first. Rank what is left by the screened value
  // and verify exactly in that order, so only the leaders need full arithmetic.
  struct Lead{float key;int q,p;}lead[136];int nl=0;
  auto cutsOf=[&](int q,Move&h)AL{const int i=ci[q],j=cj[q],k=ck[q],a=min(i,j),b=max(i,j);h.a=min(a,k);h.c=max(b,k);h.b=a+b+k-h.a-h.c;h.c--;};
  auto exact=[&](int q,Move&h,uint32_t*e,double&bonus)AL{
   const int i=ci[q],j=cj[q],k=ck[q],xi=i?P[i-1]:N,yi=i<N?P[i]:N,xj=j?P[j-1]:N,yj=P[j],xk=k?P[k-1]:N,yk=k<N?P[k]:N;
   const ll po=TO[i],pp=TP[i];
   h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);
   e[0]=junction[xi][yj];e[1]=junction[xj][yk];e[2]=junction[xk][yi];uint32_t A=e[0]+e[1]+e[2],Z=s.link[xi]+s.link[xj]+s.link[xk];
   h.dGi=int(A&524287)-int(Z&524287);h.dEi=int(A>>19)-int(Z>>19);
   bonus=relief.strength?relief.local(xi,xj,xk,yi,yj,yk,e[0],e[1],e[2],s.link[xi],s.link[xj],s.link[xk]):0.;
  };
  auto seen=[&](const Move&h){
   array<ll,3> key{s.cost+h.dC,s.Gi+h.dGi,s.Ei+h.dEi};
   for(int x=depth;x<=prevDepth;x++)if(oldKey[x]==key)return true;
   return false;
  };
  for(int t=0;t<ns;t+=8)for(unsigned f=pass[t>>3];f;f&=f-1){
   const int q=t+__builtin_ctz(f);Move h;cutsOf(q,h);
   const int p=w.freeAll?0:w.charge(h.a,h.b,h.c+1);if(p==w.forbidden)continue;
   const float v=score[q]-pf*p;if(v<=low)continue;
   const int d=p-w.before(h);
   if(v>-MARGIN){
    uint32_t e[3];double bonus;exact(q,h,e,bonus);
    double gain=room+deltaF(s,h,1,price)+bonus-pressure*d;
    if(gain>0){
     if(seen(h)||tide.avoid(s,h,gain)||!precedenceBlock(s,h))continue;
     auto trial=reply.record(s,h,g);
     if(depth&&extraSteps){
      --extraSteps;
      if(chainStep(s,w,h,d*pressure,price,pressure,depth-1)){
       reply.write(trial);return true;
      }
     }
     reply.write(trial);turn(s,w,h,d);return true;
    }
   }
   if(depth)lead[nl++]={v+lure[q],q,0};
  }
  for(int left=branch?2:1;nl;){
   int x=0;for(int i=1;i<nl;i++)if(lead[i].key>lead[x].key)x=i;
   const Lead l=lead[x];lead[x]=lead[--nl];
   if(l.key<=float(-extension))break;
   Move h;cutsOf(l.q,h);
   int u=P[h.a],y=P[h.c];
   // A recent failure ranks lower. Put it back once with the reduced key.
   if(!l.p&&uint16_t(tick-dead[u][y])<timeoutR){lead[nl++]={l.key-float(caution*scal),l.q,1};continue;}
   if(!precedenceBlock(s,h))continue;
   uint32_t e[3];double bonus;exact(l.q,h,e,bonus);
   if(seen(h)||(more.b&&h.a==more.a&&h.b==more.b&&h.c==more.c))continue;
   double val=room+deltaF(s,h,1,price)+bonus;
   if(val<-1e9)continue;
   if(!more.b)more=h,remain=val,arg1=u,arg2=y;else backup=h,credit=val;
   if(!--left)break;
  }
'''+s[b:]
    R('  double second=best,credit=0.;\n','  double credit=0.;\n')
Path(sys.argv[2]).write_text(s)
