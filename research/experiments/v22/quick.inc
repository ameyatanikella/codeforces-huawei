static int tableQ[505][32],slotsQ[25][32];
static uint32_t junction[505][505];
static int extended=0;
static void fillQ(int u,unsigned sh){
 int cs=min(sh,(unsigned)PREFN[u]);
 for(int i=0;i<32;++i){
  int h=slotsQ[cs][i];tableQ[u][i]=cs?PREF[u*24+h]:u;
 }
}
static void initQ(unsigned sh){
 for(int k=1;k<=24;++k){
  double prob=0,g=0;int j=0;
  for(int i=1;i<=k;++i)g+=1.0/i;
  for(int i=0;i<k;++i){
   prob+=g/k;g-=1.0/(i+1);
   while(j<32&&(j+.5)<32*prob)slotsQ[k][j++]=i;
  }
 }
 for(int u=0;u<N;++u){
  fillQ(u,sh);
  for(int v=0;v<N;++v)junction[u][v]=sr(u,v);
 }
}
static inline bool quick(const State&s,RNG&rng,Move&m){
 uint64_t r=rng.next();
 int u=int((uint64_t(uint32_t(r))*N)>>32);
 if((r&3)==0&&BADN)u=BADA[((r>>16&65535)*BADN)>>16];
 int x=s.pos[u],e=tableQ[u][(r>>35)&31];
 int v=e&65535;
 if(((r>>48)&3)==0&&recent.count>=4){
  v=recent.next[u][((r>>56)*recent.count)>>8];if(v<0)return false;
  e=v;
 }
 int y=s.pos[v];
 if(y==x||y==x+1)return false;
 bool left=x<y;
 bool side=((e>>16)&&((r>>40)&3))?bool(e>>17):bool(r>>42&1);
 int gap=1+int(((r>>50&65535)*6)>>14);
 if(((r>>43)&7)<3)gap=side?coalFwd[v]:coalBwd[u];
 if(extended){
  if(side?(x+int(left)<lo[v]-8||x+int(left)>hi[v]+8):(y-int(left)<lo[u]-8||y-int(left)>hi[u]+8))return false;
 }
 int z=side?y+gap:x+1-gap;
 int a=m.a=left?min(x+1,max(0,z)):y;
 int b=m.b=left?(side?y:x+1):min(x,max(y+1,z));
 int c=left?max(y,min(N,z)):x+1;m.c=c-1;
 int i=a?s.p[a-1]:N,j=s.p[b-1],k=s.p[c-1],A=s.p[a],D=s.p[b],C=c==N?N:s.p[c];
 uint32_t w1=junction[i][D],w2=junction[j][C],w3=junction[k][A];
 uint32_t r1=junction[i][A],r2=junction[j][D],r3=junction[k][C];
 m.dGi=int((w1&131071)+(w2&131071)+(w3&131071))-int((r1&131071)+(r2&131071)+(r3&131071));
 m.dEi=int((w1>>17)+(w2>>17)+(w3>>17))-int((r1>>17)+(r2>>17)+(r3>>17));
 m.dC=(s.PO[c]-s.PO[b])*(s.PP[b]-s.PP[a])-(s.PP[c]-s.PP[b])*(s.PO[b]-s.PO[a]);
 return true;
}
