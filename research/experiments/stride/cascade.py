inject('static int nextK,stepK;', '''
// In a proposed rotation there are three new arcs. Keep the two that
// jointly pay for the move and let the third drive a continuation.
// The same reservation value ranks the moves and selects the open arc.
static double credit=atof(envs("CR",".85")),reserveGap=atof(envs("RS",".1")),strength=atof(envs("ST","1"));
static int blockLimit=atoi(envs("EXT","4")),rate=atoi(envs("CASC","6")),oldRate=atoi(envs("OLD","3")),look=atoi(envs("LOOK","1"));
static double excursion=atof(envs("EXC","2.18"));
static double dualLoss(int a,int b,double u){
 if(a==N||b==N)return 0.;
 uint32_t e=junction[a][b];
 return res[a]+bid[b]-(e&524287)*u+(e>>19)*2e-6;
}
static inline bool cascade(const State&s,RNG&r,Move&m,double invT,double price,double&carry){
 uint64_t a=r.next(),b=r.next();
 int u=int((uint64_t(uint32_t(a))*N)>>32);
 if(int(a>>56&15)<activeP&&na)u=active[((a>>16&65535)*na)>>16];
 else if(!(a&3)&&BADN)u=BADA[((a>>16&65535)*BADN)>>16];
 int v=tableQ[u][a>>35&31]&65535;
 if(a>>63&&nr[u]){
  v=u;u=invQ[v][slotsQ[nr[v]][a>>35&31]];
 }else if(int(a>>46&7)<oldRate&&recent.count>=4){
  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;
 }
 int i=s.pos[u]+1,j=s.pos[v];
 if(i==j||i==j+1)return false;
 int x=i<N?s.p[i]:N,y=j?s.p[j-1]:N;
 uint32_t l=junction[u][v],h=junction[u][x]+junction[y][v];
 ll q=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
 double P=INV_B*price*p,Q=INV_B*price*q,t=1/invT,g=s.invQG*.001;
 double best=-strength*t*3;
 int arg=-1;
 for(int side=0;side<2;side++){
  int len=i>j?i-j-1:side?N-j:i;
  if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)continue;
  int lim=min(len,blockLimit);
  for(int z=1;z<=lim;++z){
   int k=side?j+z:i-z;
   int o=k?s.p[k-1]:N,d=k<N?s.p[k]:N;
   uint32_t ge=l+junction[y][d]+junction[o][x],old=h+junction[o][d];
   int dg=int(ge&524287)-int(old&524287),dr=int(ge>>19)-int(old>>19);
   double coin=coins[b&4095]*t;b=(b<<13)^(b>>11)^a;
   double f=dg*g-dr*2e-6-(s.PO[k]-s.PO[i])*P+(s.PP[k]-s.PP[i])*Q+coin;
   if(f+scal<best)continue;
   double debt=max({dualLoss(y,d,g),dualLoss(o,x,g),0.});
   double key=f+(f>0?scal*.7:min(scal*.7,debt*credit));
   if(key>best){
    best=key;arg=k;m.dGi=dg;m.dEi=dr;carry=coin;
   }
  }
 }
 if(arg<0)return false;
 m.a=min({i,j,arg});m.c=max({i,j,arg})-1;m.b=i+j+arg-m.a-m.c-1;
 m.dC=(s.PO[arg]-s.PO[i])*p-(s.PP[arg]-s.PP[i])*q;
 return true;
}''')
change('layers=7;recovery=2.18;', 'layers=7;recovery=excursion;weightR=credit;')
change('if(z<low)g=k,low=z;', 'if(look)z-=res[x]+bid[y];\n  if(z<low)g=k,low=z;')
change('if((int)(rng.s>>48&15)<chance){', '''if(int((rng.s>>48)&15)<rate){
    if(!cascade(s,rng,m,invT,price,carry))continue;
   }else if((int)(rng.s>>48&15)<chance){''')
change(' if(v==w.forbidden)return false;',' if(v==w.forbidden||(v>0&&room-v*pressure< -reserveGap*scal-extension))return false;')
change('if(d+grant>bump&&precedenceBlock(s,m)){','if(d+grant*strength>bump&&precedenceBlock(s,m)){')
