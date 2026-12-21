 // P is the incumbent prefix. Every sampled prefix S is determined by
 // two disjoint projections, P minus S (left) and S minus P (right).
 // Both projections have the same cardinality. Recombine only ideals.
 int take=atoi(envs("ZIPROWS","192")),lim=atoi(envs("ZIPH","5")),
     per=atoi(envs("ZIPPER","12")),more=atoi(envs("ZIPADD","144"));
 struct Part{
  U64 left=0,mask=0,seen[8]={};
  int count=0;
  bool has(int v)const{return (seen[v/64]>>(v%64))&1;}
 } side[M];
 U64 originSet[8];
 void resetParts(){
  for(int i=0;i<min(take,n);i++)side[i]=Part{};
  fill_n(originSet,8,0);
 }
 void multiply(Map&out,const State&s,int k){
  int count=min(n,take);if(!count)return;
  int L[17][64],R[17][64],a[17]={},b[17]={};
  U64 first[17][64],second[17][64];
  int x=s.p[k];
  originSet[x/64]|=1ULL<<(x%64);
  for(int q=0;q<count;q++){
   int row=n-1-int((long long)q*n/count);
   Part&z=side[q];int v=p[row][k];
   if(v!=x){
    if(!z.has(x))z.left^=key[x],z.mask^=tag[x],++z.count;
    if(s.pos[v]<k)z.left^=key[v],z.mask^=tag[v],--z.count;
   }
   z.seen[v/64]|=1ULL<<(v%64);
   int h=z.count;
   if(!h||h>lim)continue;
   auto record=[&](int&d,U64 value,U64*ids,int*rows){
    if(d>=per)return;
    for(int t=0;t<d;t++)if(ids[t]==value)return;
    ids[d]=value;rows[d++]=q;
   };
   record(a[h],z.left,first[h],L[h]);
   record(b[h],bits[row]^bits[n]^z.left,second[h],R[h]);
  }
  int bound=min(M-1,out.count+more);
  for(int h=1;h<=lim;h++)for(int i=0;i<a[h];i++)for(int j=0;j<b[h];j++){
   if(out.count>=bound)return;
   auto&l=side[L[h][i]];
   int q=R[h][j],row=n-1-int((long long)q*n/count);
   auto&r=side[q];
   U64 id=bits[row]^l.left^r.left;
   if(out.row[out.slot(id)])continue;
   // A reference ideal has no edge from the right to the left.
   // The two sources are ideals. Only left-to-right edges can fail.
   bool good=true;
   for(int m=0;m<(N+63)/64&&good;m++){
    U64 a=r.seen[m]&~originSet[m];
    while(a){
     int v=m*64+__builtin_ctzll(a);a&=a-1;
     for(int u:pred[v])if(s.pos[u]<=k&&!l.has(u)){good=false;break;}
     if(!good)break;
    }
   }
   if(good)out.add(id,trace[row]^l.mask^r.mask);
  }
 }
