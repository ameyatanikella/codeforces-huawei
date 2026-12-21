// Patch the weakest join using popular transfers. In addition to
// joining one side, request both endpoints in one cyclic exchange.
static int kiln(const State&s,int g,Chronicle::Trio*t,int n,int depth){
 if(!cinder.on)return n;
 int mode=cinder.mode;
 if((mode&1)&&!chronicle.active)return n;
 if((mode&2)&&chronicle.active)return n;
 if((mode&4)&&!depth)return n;
 if((mode&524288)&&prevDepth>depth)return n;
 int u=s.p[g-1],v=s.p[g],start=n;
 auto send=[&](int i,int j,int k){
  if(i<j?(k<i||k>j):(k>j&&k<i)){
   if(n>=start+24)return;
   if((mode&4194304)&&min(abs(i-k),abs(j-k))>7)return;
   if(mode&2097152){
    int a=min(i,min(j,k)),b=max(i,max(j,k)),m=i+j+k-a-b;
    if(WindowPenalty::distance(s.p[a],b-m+a)>8||WindowPenalty::distance(s.p[m],a)>8)return;
   }
   t[n++]={i,j,k};++cinder.extra;
  }
 };
 auto &p=cinder.in[v],&q=cinder.out[u];
 int cap=mode&65536?1:mode&131072?5:2;
 int l=0,h=0,first[8],last[8];
 for(int i=0;i<p.n&&l<cap;i++){
  int a=p.id[i];if(a==u)continue;
  int x=s.pos[a]+1;if(x==g+1)continue;
  first[l++]=x;
  if(!(mode&262144)){
   int k=mode&1048576?coalBwd[a]:1;
   send(x,g,max(0,x-k));
   send(x,g,min(N,g+(mode&1048576?coalFwd[v]:1)));
  }
 }
 for(int i=0;i<q.n&&h<cap;i++){
  int b=q.id[i];if(b==v)continue;
  int x=s.pos[b];if(x+1==g)continue;
  last[h++]=x;
  if(!(mode&262144)){
   send(g,x,max(0,g-(mode&1048576?coalBwd[u]:1)));
   send(g,x,min(N,x+(mode&1048576?coalFwd[b]:1)));
  }
 }
 if(!(mode&8388608))for(int i=0;i<h;i++)for(int j=0;j<l;j++)send(g,last[i],first[j]);
 return n;
}
