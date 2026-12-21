from pathlib import Path
exec(open('base.py').read().split('def start')[0])
s=Path('release.cpp').read_text()
pre('static int invK,invQ[505][12],nr[505];','''// Try middle vertices selected by the sum of both link utilities.
static int nb,dual,wide;
static short via[501][501][4];
static void markVia(){
 for(int i=0;i<N;i++) {
  double best[501][4];
  for(int j=0;j<N;j++)for(int h=0;h<4;h++)best[j][h]=-1e4,via[i][j][h]=-1;
  for(int z=0;z<min(24,(int)preferred[i].size());z++){
   int w=preferred[i][z];
   double left=weight[i][w]-.75*(res[w]+bid[w]);
   for(int j=0;j<N;j++){
    double g=left+weight[w][j];
    if(g<=best[j][3])continue;
    int h=3;
    while(h&&best[j][h-1]<g)best[j][h]=best[j][h-1],via[i][j][h]=via[i][j][h-1],--h;
    best[j][h]=g;via[i][j][h]=w;
   }
  }
 }
}''')
rep('if(invK&&N>=50)prepareIncoming();','''if(invK&&N>=50)prepareIncoming();
 nb=atoi(envs("VIA","0"));dual=atoi(envs("DUAL","0"));wide=atoi(envs("WIDE","0"));
 if(nb&&N>=50)markVia();''')
rep('  if(z<low)g=k,low=z;', '  z-=(dual*.01)*(res[x]+bid[y]);if(z<low)g=k,low=z;')
rep('  for(int t=0;t<nextK&&span;++t){','  for(int t=-nb;t<nextK&&span;++t){')
rep('   int z=(t>>1)%span;', '   int z=t<0?0:(t>>1)%span;')
rep('   if(z<limit)j=s.pos[PREF[u*24+z]&65535];','''   if(t<0){
    int w=via[u][v][t+nb];if(w<0)continue;j=s.pos[w];
   }else if(z<limit)j=s.pos[PREF[u*24+z]&65535];''')
rep('   bool side=t&1;int len=1+t/(2*span);','   bool side=t<0||(t&1);int len=t<0?1:1+t/(2*span);')
rep('   if(k==a||k==b)continue;\n   Move h;h.a=min(a,k);','   if(k==a||k==b)continue;\n   if(t>=0&&wide&&len>=2){int e=side?(i>j?a:b):(i>j?b:a);int g=side?coalFwd[s.p[e]]:coalBwd[s.p[e-1]];if(g>len&&g<wide){int x=side?e+g:e-g;if(x>0&&x<N&&(i<j||(a<x&&x<b)))k=x;}}\n   Move h;h.a=min(a,k);')
put('bridge.cpp')
