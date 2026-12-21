inject('static void mirror(','''// Keep one long subsequence fixed. All selected vertices may be
// interleaved in any order and at any feasible slot. A state uses the
// number of fixed vertices consumed, the subset, and its final vertex.
static void weave(State&s,RNG&r,double stop){
 constexpr int K=5,H=1<<K;
 if(N<=K||elapsed()>=stop)return;
 int sel[K],fixed[505],id[505],need[505]={},base[505]={};
 fill_n(id,N,-1);
 for(int i=0;i<K;i++){
  int v=r.range(N);
  if(i&&PREFN[sel[i-1]])v=PREF[24*sel[i-1]+r.range(min(6,PREFN[sel[i-1]]))]&65535;
  else if(BADN)v=BADA[r.range(BADN)];
  if(i&&r.range(2))v=s.p[(s.pos[sel[i-1]]+1)%N];
  while(id[v]>=0)v=r.range(N);
  id[v]=i;sel[i]=v;
 }
 int n=0;ll po[505]={},add[H]={};
 for(int v:s.p){
  if(id[v]<0)fixed[n]=v,po[n+1]=po[n]+O[v],++n;
  for(int y:succ[v]){
   if(id[v]>=0)need[y]|=1<<id[v];
   else base[y]=n;
  }
 }
 for(int m=1;m<H;m++)add[m]=add[m&(m-1)]+O[sel[__builtin_ctz(m)]];
 static signed char back[505][H][K+1];
 double d[2][H][K+1];
 auto clear=[&](int j){for(auto&line:d[j&1])fill_n(line,K+1,-1e30);};
 clear(0);d[0][0][K]=0;
 for(int k=0;k<=n;k++){
  if(!(k&31)&&elapsed()>=stop)return;
  clear(k+1);
  for(int m=0;m<H;m++){
   int t=k+__builtin_popcount(m);
   ll ctx=po[k]+add[m];
   for(int bits=(H-1-m)|((k<n)<<K);bits;bits&=bits-1){
    int j=__builtin_ctz(bits),v=j==K?fixed[k]:sel[j];
    if(t<lo[v]||t>hi[v]||(need[v]&~m)||base[v]>k)continue;
    int prev=-1;double g=-1e25;
    for(int q=m|1<<K;q;q&=q-1){
     int h=__builtin_ctz(q);
     double b=d[k&1][m][h];if(b< -1e20)continue;
     int u=h==K?(k?fixed[k-1]:-1):sel[h];
     double e=b+sv(u,v)*s.invQG-.002*rv(u,v);
     if(e>g)g=e,prev=h;
    }
    if(prev<0)continue;
    int a=k+(j==K),b=m|(j==K?0:1<<j);
    d[a&1][b][j]=g-(ctx-s.PO[s.pos[v]])*PIN[v]*INV_B;
    back[a][b][j]=prev;
   }
  }
 }
 int m=H-1,k=n;
 auto row=d[n&1][m];
 int h=int(max_element(row,row+K+1)-row);
 if(row[h]<s.G*s.invQG-.002*s.E+1e-12)return;
 auto p=s.p;
 for(int i=N-1;i>=0;i--){
  int j=back[k][m][h];
  if(h==K)p[i]=fixed[--k];else p[i]=sel[h],m^=1<<h;
  h=j;
 }
 if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F()+1e-12)s.init(p),offerBest(s);
}
''')
change('    w.apply(cur,rng,TL*.98);','''    while(elapsed()<TL*.962)weave(cur,rng,TL*.962);
    w.apply(cur,rng,TL*.98);''')
