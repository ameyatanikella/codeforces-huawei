from pathlib import Path
s=Path('hyb3e.cpp').read_text()
s=s.replace('static int invK,','static const int orbit=atoi(getenv("TUNE")?getenv("TUNE"):"0");\nstatic int invK,')
s=s.replace('static void prepareIncoming(){','''// Re-evaluate the incoming list in position order, charging the cheaper
// of the two ways to bring the endpoints together.
static void reroute(const State&s,int v){
 int j=s.pos[v],*row=invQ[v];
 double best[12];
 for(int z=0;z<nr[v];++z){
  int u=row[z],i=s.pos[u],t=s.at(i+1);
  auto price=[&](int a,int l,int r){
   double c=((s.PO[r]-s.PO[l])*PIN[a]-(s.PP[r]-s.PP[l])*O[a])*INV_B;
   return clamp(c,-.5*scal,3*scal)+scal*min(1.,.13*WindowPenalty::distance(a,r-(l<r)));
  };
  double loss=t<0?0:sv(u,t)*s.invQG-.002*rv(u,t)-bid[t];
  double q=weight[u][v]-.52*res[u]-.35*loss-min(price(u,i,j),price(v,j,i+1))-scal*(.46*abs(i-j)/N+2*(i+1==j));
  int h=z;while(h&&best[h-1]<q)best[h]=best[h-1],row[h]=row[h-1],--h;
  best[h]=q;row[h]=u;
 }
}
static void prepareIncoming(){''')
s=s.replace('     rerank(s,u);','     if(orbit&1)reroute(s,u),reroute(s,(u+1)%N);\n     rerank(s,u);')
s=s.replace('    int z=limit==n?', '    int z=limit==n?')
s=s.replace('   for(int t=0,z=0,gap=1;t<trials;t+=2){','''   if(orbit&2)for(int z=0;z<min(6,span);z++){
    int a=pi[z],b=pj[z];if(!use[z])continue;
    int l=a>b?a-1:a,r=a>b?b:b-1;
    // Preserve strong installed links by cutting after the chain they support.
    int left=a>b?a-coalBwd[P[l]]:a-coalBwd[P[l-1]];
    int right=a>b?b+coalFwd[P[r]]:b+coalFwd[P[r+1]];
    auto add=[&](int k){if(k>=0&&k<=N&&(a>b?k>b&&k<a:k<a||k>b))ci[ns]=a,cj[ns]=b,ck[ns++]=k;};
    if(a-left>2)add(left);
    if(right-b>2)add(right);
   }
   for(int t=0,z=0,gap=1;t<trials;t+=2){''')
s=s.replace('if(orbit&2)for','if(orbit&2)for')
s=s.replace('   layers=frac<.44?12:12;', '''   layers=frac<.44?12:12;
   if(orbit&4)nextK=frac<.48?20:frac<.77?30:48;''')
s=s.replace('static double weightR,limitR,pruneR,scal;', 'static double weightR,limitR,pruneR;').replace('static const int orbit=', 'static double scal;static const int orbit=')
Path('orbit22.cpp').write_text(s)
