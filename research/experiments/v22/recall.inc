static int invhist[505][16],flagH,capH,depthH,maxGap;
static inline bool bridge(const State&s,RNG&g,Move&m){
 uint64_t r=g.next();
 int u=(r&3)||!BADN?g.range(N):BADA[g.range(BADN)];
 int i=s.pos[u]+1,k0=int(r>>60),v=recent.next[u][k0];
 if((flagH&1)&&(r&4)&&PREFN[u])v=PREF[24*u+g.range(1+g.range(min(10,PREFN[u])))]&65535;
 if(v<0)return false;
 int j=s.pos[v];
 if(i==j||i==j+1)return false;
 int cut=-1,a=min(i,j),c=max(i,j),prev=s.at(j-1),nxt=s.at(i);
 for(int t=0;t<depthH;t++){
  int a0=(!t&&(flagH&2))?k0:int((r>>(8+6*t))&15);
  int k=-1;
  if(((r>>(12+6*t))&1)&&prev>=0){
   int y=recent.next[prev][a0];
   k=y<0?N:s.pos[y];
   if((flagH&4)&&((r>>(13+6*t))&1)&&PREFN[prev])k=s.pos[PREF[24*prev+g.range(min(6,PREFN[prev]))]&65535];
  }else if(nxt>=0){
   int y=invhist[nxt][a0];k=y<0?0:s.pos[y]+1;
  }
  if(k<0||(i<j?(a<=k&&k<=c):(k<=a||k>=c)))continue;
  if(min(abs(k-a),abs(k-c))>maxGap)continue;
  cut=k;break;
 }
 if(cut<0){
  if(!(flagH&8))return false;
  int gap=1+g.range(6);
  cut=(r&8)?i-gap:j+gap;
  if(cut<0||cut>N||(i>j&&(cut<=j||cut>=i)))return false;
 }
 m.a=min(a,cut);m.b=clamp(cut,a,c);m.c=max(c,cut)-1;
 deltaBlock(s,m);return true;
}
