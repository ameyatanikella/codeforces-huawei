import re
s=s.replace('M=3841,H=8192,K=12288','M=9600,H=32768,K=16384')
s=s.replace(' Trellis(){RNG r(93979);','''
 struct Pair {int a,b;};
 static constexpr int PL=1<<19,BL=1<<14;
 U64 pairKey[PL]={},tri[505],partial[M];
 int pairJob[PL],first2[3][BL]={},link[3][M],epoch[3][BL]={},step=0;
 U64 ahead[M];int keepCount=0;
 long matches=0,added=0,probes=0;
 bool ready=false;
 int slotPair(U64 v){
  int h=(v*0x9e3779b97f4a7c15ull)>>(64-19);
  while(pairKey[h]&&pairKey[h]!=v)h=(h+1)&(PL-1);
  return h;
 }
 void initPairs(){
  if(ready)return;
  ready=true;
  for(int i=0;i<N;i++)for(int j=0;j<i;j++){
   U64 v=key[i]^key[j];int h=slotPair(v);
   pairKey[h]=v;pairJob[h]=(i<<9)|j;
  }
 }
 void complete(int k,int r,int offset,Map*x,Map*y){
  if(k+1>=N||!keepCount)return;
  step++;
  int count=0;
  for(int i=0;i<3;i++) (void)i;
  // Use the first segment of the level as a scratch hash set for k+2.
  static int ep[16384],idx[16384];
  for(int j=0;j<r;j++){
   int u=p[j+offset][k+1];
   U64 h=bits[j]^key[u];
   int loc=(h*0x9e3779b97f4a7c15ull)>>(64-14);
   while(ep[loc]==step&&ahead[idx[loc]]!=h)loc=(loc+1)&16383;
   if(ep[loc]==step)continue;
   ep[loc]=step;idx[loc]=++count;ahead[count]=h;
   U64 triSig=partial[j]^tri[u];
   for(int b=0;b<3;b++){
    int h0=(triSig>>(b*14))&(BL-1);
    link[b][count]=epoch[b][h0]==step?first2[b][h0]:0;
    epoch[b][h0]=step;first2[b][h0]=count;
   }
  }
  int orig=y->count;
  for(int j=1;j<=keepCount&&y->count<M-3;j++){
   const auto&f=x->cells[j];if(f.head<0)continue;
   U64 triSig=sourceTri[j];
   for(int b=0;b<3;b++){
    int h0=(triSig>>(b*14))&(BL-1);
    if(epoch[b][h0]!=step)continue;
    for(int t=first2[b][h0];t;t=link[b][t]){
     U64 v=f.key^ahead[t];probes++;
     if(!v)continue;
     int h=slotPair(v);
     if(pairKey[h]!=v)continue;
     int a=pairJob[h]>>9,c=pairJob[h]&511;
     if((a%3)==b||(c%3)==b)continue;
     if(a%3==c%3&&b!=(a%3==0?1:0))continue;
     matches++;
     if(lo[a]<=k&&hi[a]>=k&&lo[c]<=k+1&&hi[c]>=k+1&&!isAnc(a,c))y->add(f.key^key[a],f.sig^tag[a]);
     if(lo[c]<=k&&hi[c]>=k&&lo[a]<=k+1&&hi[a]>=k+1&&!isAnc(c,a))y->add(f.key^key[c],f.sig^tag[c]);
     if(y->count>=M-3){added+=y->count-orig;return;}
    }
   }
  }
  added+=y->count-orig;
 }
 U64 sourceTri[M+1],destTri[M+1];
 Trellis(){RNG r(93979);''')
s=s.replace(' void save(const State&s,double frac){\n  if(frac<next',' void save(const State&s,double frac){\n  if(frac<next')
s=s.replace('  copy_n(s.p.data(),N,p[n]);int r=n+1-offset;', '''  bool extended=offset==0&&n>0&&elapsed()>0;
  if(extended)initPairs();
  copy_n(s.p.data(),N,p[n]);int r=n+1-offset;
  if(extended){
   for(int i=0;i<N;i++)tri[i]=((key[i]>>23)&(BL-1))<<(14*(i%3));
   fill_n(partial,r,0);sourceTri[1]=0;keepCount=1;
  }''')
s=s.replace('    trace[j]^=tag[v];by[j]=y->add(bits[j],trace[j]);','''    trace[j]^=tag[v];by[j]=y->add(bits[j],trace[j]);
    if(extended)destTri[by[j]]=partial[j]^=tri[v];''')
s=s.replace('   int q=0;\n   int ref=s.p[k]', '''   if(extended){
    int recorded=y->count;
    complete(k,r,offset,x,y);
    keepCount=recorded;copy_n(destTri+1,keepCount,sourceTri+1);
   }
   int q=0;
   int ref=s.p[k]''')
s=s.replace('   if(!q)break;\n   swap(u,v);swap(x,y);','''   if(extended)last=k+1;
   if(!q)break;
   swap(u,v);swap(x,y);''')
s=s.replace(' int size=3840;', ' int size=3840,last=0;')
if tag=='replay':
 k='    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));'
 s=s.replace('bool extended=offset==0&&n>0&&elapsed()>0;', 'bool extended=offset==-1;if(extended)offset=0;')
 s=s.replace(k,'''    if(net.n){
     State entry=cur;
     double initial=BEST_F;
     net.solve(cur,tm+5);
     double t1=elapsed(),f1=BEST_F;State win=BEST;
     BEST=cur=entry;BEST_F=initial;
     net.solve(cur,t1+5,-1);
     double t2=elapsed(),f2=BEST_F;
     fprintf(stderr,"dp %.8f %.8f %.8f %.5f %.5f %ld %ld %ld %d\\n",100*exp(initial)/U,100*(exp(f1)-exp(initial))/U,100*(exp(f2)-exp(f1))/U,t1-tm,t2-t1,net.added,net.matches,net.probes,net.last);
     if(f1>f2)BEST=cur=win,BEST_F=f1;
    }''')
