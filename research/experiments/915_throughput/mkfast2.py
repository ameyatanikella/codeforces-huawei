#!/usr/bin/env python3
"""mkfast2.py fast1.cpp OUT : screen repair candidates 8 at a time, window charges 16 at a time, block moves by vector copies"""
import sys
s=open(sys.argv[1]).read()
def r(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:90],s.count(a));s=s.replace(a,b)
r('#if defined(_WIN32) || defined(MOCK_WIN)\n#ifdef _WIN32','''typedef int VI __attribute__((vector_size(32)));
typedef unsigned VU __attribute__((vector_size(32)));
typedef float VF __attribute__((vector_size(32)));
typedef short VH __attribute__((vector_size(32)));
typedef long long VL __attribute__((vector_size(32)));
#define AL __attribute__((always_inline))
#define AI AL static inline
#if defined(__x86_64__)
#if !defined(__clang__)
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#endif
AI VI gather4(const void*p_,VI i_){return (VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},4);}
AI VI gather2(const void*p_,VI i_){return (VI)__builtin_ia32_gathersiv8si((VI){},(const int*)p_,i_,~(VI){},2)<<16>>16;}
AI unsigned lanes(VI x_){return __builtin_ia32_movmskps256((VF)x_);}
AI bool none(VH x_){return __builtin_ia32_ptestz256((VL)x_,(VL)x_);}
#else
AI VI gather4(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int*)p_)[i_[l_]];return r_;}
AI VI gather2(const void*p_,VI i_){VI r_;for(int l_=0;l_<8;l_++)r_[l_]=((const int16_t*)p_)[i_[l_]];return r_;}
AI unsigned lanes(VI x_){unsigned r_=0;for(int l_=0;l_<8;l_++)r_|=unsigned(x_[l_]<0)<<l_;return r_;}
AI bool none(VH x_){VL y_=(VL)x_;return !(y_[0]|y_[1]|y_[2]|y_[3]);}
#endif
#if defined(_WIN32) || defined(MOCK_WIN)
#ifdef _WIN32''')
# 32-bit prefix sums that behave as 64-bit in expressions
r('struct State{\n vector<int>p,pos;\n vector<ll>PO,PP;\n','struct Z32{int v;Z32(ll x=0):v(int(x)){}operator ll()const{return v;}};\nstruct State{\n vector<int>p,pos;\n Z32 PO[520],PP[520];\n')
r('  PO.assign(N+1,0);\n  PP.assign(N+1,0);\n','')
# window charge
i=s.index(' // The long part of a rotation is usually shifted only one to four');j=s.index(' using V=short __attribute__((__vector_size__(16)));')
s=s[:i]+''' // Charge once [a,b) has moved up by e-b and [b,e) down by b-a.
 int charge(int a,int b,int e)const{
  static const VH id={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
  VH sum{},bad{};
  auto load=[](const int16_t*p)AL{VH v;memcpy(&v,p,sizeof v);return v;};
  for(int r=0;r<2;r++){
   const short sh=r?a-b:e-b;const int to=r?e:b;
   for(int i=r?b:a;i<to;i+=16){
    VH x=load(LOK+i)-sh,y=load(HIK+i)+sh,d=x>y?x:y;
    d=d>0?d:(VH){};
    if(i+16>to)d&=id<short(to-i);
    bad|=d>8;sum+=d*load(weight+i);
   }
   if(!none(bad))return forbidden;
  }
  if(none(sum))return 0;
  VI t=((VI)sum<<16>>16)+((VI)sum>>16);
  return t[0]+t[1]+t[2]+t[3]+t[4]+t[5]+t[6]+t[7];
 }
'''+s[j:]
r('''  int diff=-old;
  if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)return forbidden;
  if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;
  return diff;''','''  if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)return forbidden;
  const int z=charge(a,b,c+1);
  return z==forbidden?z:z-old;''')
# block exchange
i=s.index(' int was=w.total;\n w.total+=diff;\n int start=was?w.prefix[m.a]:0;');j=s.index(' if(m.a)s.join(m.a-1);s.join(m.a+y-1);s.join(m.c);\n')
s=s[:i]+''' const int a=m.a,e=m.c+1,n=x+y;
 for(int k=a;k<e;k++)s.pos[s.p[k]]=k;
 swing<int,VI>((int*)s.PO+a+1,x,y,int(s.PO[a]-s.PO[m.b]),int(s.PO[e]-s.PO[m.b]));
 swing<int,VI>((int*)s.PP+a+1,x,y,int(s.PP[a]-s.PP[m.b]),int(s.PP[e]-s.PP[m.b]));
 swing<int16_t,VH>(w.LOK+a,x,y,x,-y);swing<int16_t,VH>(w.HIK+a,x,y,-x,y);swing<int16_t,VH>(w.weight+a,x,y,0,0);
 int was=w.total;
 w.total+=diff;
 if(was||w.total){
  int start=was?w.prefix[a]:0;
  for(int k=a;k<e;k++)w.D[k]=w.weight[k]*max(0,max(int(w.LOK[k]),int(w.HIK[k])));
  for(int k=a;k<e;k++)w.prefix[k+1]=start+=w.D[k];
  if(w.total){
   if(!was)fill(w.prefix+1,w.prefix+a+1,0);

   if(!was)fill(w.prefix+e+1,w.prefix+N+1,start);
   else if(diff)for(int k=e+1;k<=N;k++)w.prefix[k]+=diff;
  }
 }
'''+s[j:]
r('static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){','''// Exchange neighbouring runs of x and y values, adding a constant to each.
template<class T,class V>AL static inline void swing(T*A,int x,int y,int first,int second){
 T t[528];const int n=x+y,W=32/sizeof(T);
 auto carry=[](T*to,const T*from,int n,T add)AL{
  int i=0;V v;
  for(;i+W<=n;i+=W){memcpy(&v,from+i,32);v+=add;memcpy(to+i,&v,32);}
  if(i<n){
   if(n>=W){memcpy(&v,from+n-W,32);v+=add;memcpy(to+n-W,&v,32);}
   else for(;i<n;i++)to[i]=from[i]+add;
  }
 };
 carry(t,A,n,0);carry(A,t+x,y,first);carry(A+y,t,x,second);
}
static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){''')
# relief in single precision for the screen
r('double strength=0,hurdle=0,slope,unit,limit,base=0,rr[506],bb[506];','double strength=0,hurdle=0,slope,unit,limit,base=0,rr[506],bb[506];float rf[506],bf[506];')
r('  limit=.70*unit;\n }\n inline float one(','  limit=.70*unit;\n  for(int u=0;u<=N;u++)rf[u]=float(rr[u]-hurdle),bf[u]=float(bb[u]);\n }\n inline float one(')
# candidate screen
i=s.index('  // List every candidate first. The two new links of each lie far apart');j=s.index('   // Concavity bounds the log gain from above. Screen before the\n   // more expensive window')
s=s[:i]+'''  // List every candidate as three cuts, then screen eight at a time in
  // single precision with a margin. Survivors get the exact test in order.
  alignas(32) static int ci[136],cj[136],ck[136];
  int ns=0;
  const int*P=s.p.data(),*Q=s.pos.data();const Z32*TO=s.PO,*TP=s.PP;
  for(int t=tc;t--;){
   auto&o=options[t];if(o.i==o.j||o.i==o.j+1)continue;
   ci[ns]=o.i;cj[ns]=o.j;ck[ns++]=o.k;
  }
  if(trials){
   int pi[12],pj[12];
   for(int z0=0;z0<span;z0++){
    int z=limit==n?(z0>>1)+((z0&1)?limit:0):z0,i=g,j=g;
    if(z<limit)j=Q[PREF[u*24+z]&65535];
    else i=Q[invQ[v][z-limit]]+1;
    pi[z0]=i==j||i==j+1?-1:i;pj[z0]=j;
   }
   for(int t=0,z=0,gap=1;t<trials;t+=2){
    int i=pi[z],j=pj[z];
    if(i>=0){
     const int a=min(i,j),b=max(i,j);
     ci[ns]=ci[ns+1]=i;cj[ns]=cj[ns+1]=j;
     ck[ns]=i>j?max(a+1,b-gap):max(0,a-gap);
     ck[ns+1]=i>j?min(b-1,a+gap):min(N,b+gap);ns+=2;
    }
    if(++z==span)z=0,++gap;
   }
  }
  for(int t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;
  const VI M=(VI){}+524287;
  const float sf=.001*s.invQG,cf=price*INV_B,pf=pressure,sc=.72*scal,sl=relief.slope,li=relief.limit,st=relief.strength,rm=room;
  const int*lk=(const int*)s.link,*jn=(const int*)junction;
  auto cvt=[](VI x)AL{return __builtin_convertvector(x,VF);};
  auto ahead=[&](VI q)AL{VI x=gather4(P,q-(q>0?(VI){}+1:(VI){}));return q==0?(VI){}+N:x;};
  auto behind=[&](VI q)AL{VI x=gather4(P,q+(q==N));return q==N?(VI){}+N:x;};
  auto ease=[&](VI x,VI y,VI e)AL{
   VF z=(VF)gather4(relief.rf,x)+(VF)gather4(relief.bf,y)-cvt(e&M)*sl+cvt((VI)((VU)e>>19))*2e-6f;
   z=z>0?z:(VF){};return z<li?z:(VF){}+li;
  };
  for(int t=0;t<ns;t+=8){
   const VI I=*(VI*)(ci+t),J=*(VI*)(cj+t),K=*(VI*)(ck+t),lo2=I<J?I:J,hi2=I+J-lo2,L=lo2<K?lo2:K,D=hi2>K?hi2:K,C=I+J+K-L-D;
   VI ok=(K!=lo2)&(K!=hi2)&~((L==m.a)&(D==m.c+1)&(C==cuts[1]));
   if(!w.freeAll)ok&=(gather2(w.HIK,L)+D-C<=8)&(gather2(w.LOK,C)+C-L<=8);
   if(none((VH)ok))continue;
   const VI x1=ahead(I),y1=behind(I),x2=ahead(J),y2=behind(J),x3=ahead(K),y3=behind(K);
   const VI f1=gather4(jn,x1*505+y2),f2=gather4(jn,x2*505+y3),f3=gather4(jn,x3*505+y1);
   const VI l1=gather4(lk,x1),l2=gather4(lk,x2),l3=gather4(lk,x3);
   const VU A=(VU)(f1+f2+f3),Z=(VU)(l1+l2+l3);
   const VI po=gather4(TO,I),pp=gather4(TP,I);
   VF rem=rm+cvt((VI)(A&(VU)M)-(VI)(Z&(VU)M))*sf-cvt((VI)(A>>19)-(VI)(Z>>19))*2e-6f
     -(cvt(gather4(TO,K)-po)*cvt(gather4(TP,J)-pp)-cvt(gather4(TP,K)-pp)*cvt(gather4(TO,J)-po))*cf;
   if(w.total)rem+=pf*cvt(gather4(w.prefix,D)-gather4(w.prefix,L));
   const float low=float(bound)-1e-6f;
   if(st){
    ok&=rem+sc>low;
    if(none((VH)ok))continue;
    rem+=st*(ease(x1,y2,f1)+ease(x2,y3,f2)+ease(x3,y1,f3)-ease(x1,y1,l1)-ease(x2,y2,l2)-ease(x3,y3,l3));
   }
   ok&=rem>low;
   for(unsigned f=lanes(ok);f;f&=f-1){
   const int q=t+__builtin_ctz(f),i=ci[q],j=cj[q],k=ck[q],a=min(i,j),b=max(i,j),L=min(a,k),D=max(b,k),C=a+b+k-L-D;
   const int xi=i?P[i-1]:N,yi=i<N?P[i]:N,xj=j?P[j-1]:N,yj=P[j],xk=k?P[k-1]:N,yk=k<N?P[k]:N;
   const ll po=TO[i],pp=TP[i];
   Move h;h.a=L;h.b=C;h.c=D-1;h.dC=(TO[k]-po)*(TP[j]-pp)-(TP[k]-pp)*(TO[j]-po);
   uint32_t e1=junction[xi][yj],e2=junction[xj][yk],e3=junction[xk][yi],A=e1+e2+e3,Z=s.link[xi]+s.link[xj]+s.link[xk];
   h.dGi=int(A&524287)-int(Z&524287);h.dEi=int(A>>19)-int(Z>>19);
'''+s[j:]
r('  const int a0=s.p[g-1],b0=s.p[g];','')
open(sys.argv[2],'w').write(s)
