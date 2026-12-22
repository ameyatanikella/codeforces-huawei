// Two recorded prefix sets can be nested although neither order
// contains the intermediate prefix that would let the DP join them.
// Store the two intervening vertices as an XOR pair. Recover either
// intermediate ideal in constant expected time, respecting precedences.
uint16_t couple[1<<18]={};
bool ready=false;
CONF_LATTICE
int hashpair(U64 x){return (x*0xd6e8feb86659fd93ULL)>>(64-18);}
void prepare(){
 if(ready)return;
 ready=true;
 for(int i=0;i<N;i++)for(int j=0;j<i;j++){
  int h=hashpair(key[i]^key[j]);
  while(couple[h])h=(h+1)&262143;
  couple[h]=i+1;
 }
 VERIFY_PAIR
}
int lookup(U64 x){
 for(int h=hashpair(x);couple[h];h=(h+1)&262143){
  int a=couple[h]-1,b=(x^a)&511;
  if(b<N&&(key[a]^key[b])==x)return a;
 }
 return -1;
}
void extend(Map*y,int r,int k,int offset){
 if(!mode||k+1>=N)return;
 int q=r-1;
 auto arc=[&](int a,int b){
  if(y->count>=M)return;
  int u=p[a+offset][k],v=p[b+offset][k+1];
  if(bits[a]==bits[b]&&!(mode&8))return;
  U64 x=bits[a]^key[u],diff=x^bits[b]^key[v];
  int i=lookup(diff);if(i<0)return;
  int j=(diff^i)&511;
  VERIFY_LINK
  auto place=[&](int t,int z){
   if(t==u||z==v||lo[t]>k||hi[t]<k||isAnc(t,z)||y->count>=M)return;
   // Legal from the shorter prefix, the longer one is an order ideal.
   if(x==0&&k) return;
   y->add(x^key[t],trace[a]^tag[u]^tag[t]);
  };
  place(i,j);place(j,i);
 };
 int hop=(mode&16)?4:(mode&32)?2:1;
 for(int i=q-1;i>=0&&y->count<M;i-=hop){
  if(mode&1)arc(i,q),arc(q,i);
  if((mode&2)&&i>0)arc(i-1,i),arc(i,i-1);
  if(mode&4){
   int j=i>((mode&64)?6:28)?i-((mode&64)?7:29):q;
   arc(i,j);arc(j,i);
  }
  if((mode&8)&&!(mode&7))arc(i,i);
 }
}
