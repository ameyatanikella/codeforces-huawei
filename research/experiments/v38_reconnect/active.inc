// After a successful rotation, remember the changed tail with the
// weakest new successor. Only the proposal distribution sees this log.
static int trail[128],trailCount;
static void markJoin(const State&s,const Move&m){
 int tail=-1,score=100000;
 for(int k:{m.a,m.a+m.c+1-m.b,m.c+1}){
  if(k&&k<N){
   int u=s.p[k-1],v=s.p[k];
   int z=merit[u][v];
   if(z<score)score=z,tail=u;
  }
 }
 if(tail>=0)trail[(trailCount++)&127]=tail;
}
static inline int chooseTail(uint64_t w){
 int u=int((uint64_t(uint32_t(w))*N)>>32);
 if(int(w>>56&15)<activeP&&na)u=active[((w>>16&65535)*na)>>16];
 else if(!(w&3)&&BADN)u=BADA[((w>>16&65535)*BADN)>>16];
 int nearTail=trail[(trailCount+127-int(w>>8&MASK))&127];
 return int(w>>32&7)<RATE&&trailCount>=128?nearTail:u;
}
