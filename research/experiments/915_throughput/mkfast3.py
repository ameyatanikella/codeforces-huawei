#!/usr/bin/env python3
"""mkfast3.py fast2.cpp OUT : slide the long block with loads ahead of stores, list and screen without branches"""
import sys
s=open(sys.argv[1]).read()
def r(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:90],s.count(a));s=s.replace(a,b)
r('typedef long long VL __attribute__((vector_size(32)));\n','typedef long long VL __attribute__((vector_size(32)));\ntypedef short VS __attribute__((vector_size(16)));\n')
r(' uint32_t link[506]={};',' uint32_t link[512]={};')
# room behind the route so that eight entries can always be written
r(' if(shortlist)initQ(shortlist),s.rebuild(0,N-1);\n',' if(shortlist)initQ(shortlist),s.rebuild(0,N-1);\n s.p.reserve(N+16);\n')
r(',D[505],multiplier[505];',',D[520],multiplier[505];')
i=s.index(' int *p=s.p.data()+m.a,x=m.b-m.a,y=m.c+1-m.b,t[505];\n if(x<y){\n',s.index('static inline void turn('));j=s.index(' if(m.a)s.join(m.a-1);s.join(m.a+y-1);s.join(m.c);\n')
old=s[i:j]
s=s[:i]+''' const int a=m.a,x=m.b-a,y=m.c+1-m.b,n=x+y,e=a+n,q=min(x,y);
 int*p=s.p.data();
 if(q<=4){
  // One block is short. Keep it aside and slide the long one past it, so
  // that every load stays ahead of the stores.
  static const VI id={0,1,2,3,4,5,6,7};
  static const VS is={0,1,2,3,4,5,6,7};
  const bool up=x<=y;
  const int l=n-q,from=up?q:-q,first=up?0:q,put=a+(up?l:0),take=up?a:m.b;
  const int dO=up?int(s.PO[a]-s.PO[m.b]):int(s.PO[e]-s.PO[m.b]),dP=up?int(s.PP[a]-s.PP[m.b]):int(s.PP[e]-s.PP[m.b]);
  int held[4];for(int k=0;k<q;k++)held[k]=p[take+k];
  int*const TO=(int*)s.PO+1,*const TP=(int*)s.PP+1;
  auto step=[&](int o)AL{
   // positions a+first+o .. +7 of the long block
   const int k=a+first+o;
   const VI in=id<l-o;const VS is2=is<short(l-o);
   auto wide=[&](int*A,int add)AL{VI v,w;memcpy(&v,A+k+from,32);memcpy(&w,A+k,32);v=in?v+add:w;memcpy(A+k,&v,32);};
   auto half=[&](int16_t*A,int add)AL{VS v,w;memcpy(&v,A+k+from,16);memcpy(&w,A+k,16);v=is2?v+short(add):w;memcpy(A+k,&v,16);return v;};
   wide(p,0);wide(TO,dO);wide(TP,dP);
   half(w.LOK,from);half(w.HIK,-from);half(w.weight,0);
  };
  if(up)for(int o=0;o<l;o+=8)step(o);
  else for(int o=(l-1)&~7;o>=0;o-=8)step(o);
  int uo=TO[put-1],up2=TP[put-1];
  for(int k=0;k<q;k++){
   const int v=held[k],z=put+k;const auto&f=data0[v];
   p[z]=v;TO[z]=uo+=f.o;TP[z]=up2+=f.p;
   w.LOK[z]=f.e-z;w.HIK[z]=z-f.l;w.weight[z]=w.multiplier[v];
  }
  for(int k=a;k<e;k++)s.pos[p[k]]=k;
 }else{
  int*z=p+a,t[505];
  if(x<y){
   memcpy(t,z,sizeof(int)*x);memmove(z,z+x,sizeof(int)*y);memcpy(z+y,t,sizeof(int)*x);
  }else{
   memcpy(t,z+x,sizeof(int)*y);memmove(z+y,z,sizeof(int)*x);memcpy(z,t,sizeof(int)*y);
  }
  ll o=s.PO[a],r=s.PP[a];
  for(int k=a;k<e;k++){
   int v=p[k];auto&z=data0[v];s.pos[v]=k;
   s.PO[k+1]=o+=z.o;s.PP[k+1]=r+=z.p;
   w.LOK[k]=z.e-k;w.HIK[k]=k-z.l;w.weight[k]=w.multiplier[v];
  }
 }
 int was=w.total;
 w.total+=diff;
 if(was||w.total){
  int start=was?w.prefix[a]:0;
  for(int k=a;k<e;k+=8){
   VS u,v,c;memcpy(&u,w.LOK+k,16);memcpy(&v,w.HIK+k,16);memcpy(&c,w.weight+k,16);
   u=u>v?u:v;u=u>0?u:(VS){};u*=c;
   VI d=__builtin_convertvector(u,VI);memcpy(w.D+k,&d,32);
  }
  if(e<N){ // the last group may have run past the block: same values, so nothing to restore
  }
  for(int k=a;k<e;k++)w.prefix[k+1]=start+=w.D[k];
  if(w.total){
   if(!was)fill(w.prefix+1,w.prefix+a+1,0);

   if(!was)fill(w.prefix+e+1,w.prefix+N+1,start);
   else if(diff)for(int k=e+1;k<=N;k++)w.prefix[k]+=diff;
  }
 }
'''+s[j:]
s=s.replace('''  if(e<N){ // the last group may have run past the block: same values, so nothing to restore
  }
''','')
# listing without branches
i=s.index('   int pi[12],pj[12];\n');j=s.index('  for(int t=ns;t&7;t++)ci[t]=ck[t]=1,cj[t]=2;')
s=s[:i]+'''   int pi[12],pj[12],k0[12],k1[12],l0[12],h1[12],use[12];
   for(int z0=0;z0<span;z0++){
    int z=limit==n?(z0>>1)+((z0&1)?limit:0):z0,i=g,j=g;
    if(z<limit)j=Q[PREF[u*24+z]&65535];
    else i=Q[invQ[v][z-limit]]+1;
    const bool in=i>j;const int a=in?j:i,b=in?i:j;
    pi[z0]=i;pj[z0]=j;use[z0]=2*int((i!=j)&(i!=j+1));
    k0[z0]=in?b:a;l0[z0]=in?a+1:0;k1[z0]=in?a:b;h1[z0]=in?b-1:N;
   }
   for(int t=0,z=0,gap=1;t<trials;t+=2){
    ci[ns]=ci[ns+1]=pi[z];cj[ns]=cj[ns+1]=pj[z];
    ck[ns]=max(l0[z],k0[z]-gap);ck[ns+1]=min(h1[z],k1[z]+gap);ns+=use[z];
    if(++z==span)z=0,++gap;
   }
  }
'''+s[j:]
# screening without branches: score every group first
r('  for(int t=0;t<ns;t+=8){\n   const VI I=','  alignas(32) static float score[136];static unsigned char pass[17];\n  {const float low=float(bound)-1e-6f;\n  for(int t=0;t<ns;t+=8){\n   const VI I=')
r('''   if(none((VH)ok))continue;
   const VI x1=ahead(I)''','''   const VI x1=ahead(I)''')
r('   const float low=float(bound)-1e-6f;\n   if(st){\n    ok&=rem+sc>low;\n    if(none((VH)ok))continue;\n','   if(st){\n    ok&=rem+sc>low;\n')
r('''   ok&=rem>low;
   for(unsigned f=lanes(ok);f;f&=f-1){
''','''   *(VF*)(score+t)=rem;pass[t>>3]=lanes(ok&(rem>low));
  }}
  for(int t=0;t<ns;t+=8){
   for(unsigned f=pass[t>>3];f;f&=f-1){
   if(score[t+__builtin_ctz(f)]<=float(bound)-1e-6f)continue;
''')
open(sys.argv[2],'w').write(s)
