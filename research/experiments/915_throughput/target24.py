from pathlib import Path
s=Path('hyb3b.cpp').read_text()
def change(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
g=Path('../opus915/mkguide.py').read_text()
post=g[g.index('static void posterior'):g.index(' guided=true;')]
post=post.replace(' double t0=elapsed();','').replace('if(gd.K>GMAX*N)return;','').replace('setBeta(GB);gd.sweep(GSW,GST','setBeta(20);gd.sweep(6,12')+'}\n'
change('static bool build(State&cur,double stop){',post+'static bool build(State&cur,double stop){')
change('static int oldP=2,GAP=6,coalP=3;', '''static int oldP=2,GAP=6,coalP=3;
static int mask24;
static float odds[505][505];
static short focus24[4096];
static void aim24(const State&s,double unit){
 double w[505],z=0;
 for(int u=0;u<N;u++){
  int v=s.at(s.pos[u]+1);double a=0;
  if(v>=0){
   if(mask24&1)a+=clamp(-odds[u][v]*2/unit,0.,1.);
   if(mask24&4)a+=clamp((res[u]+bid[v]-sv(u,v)*s.invQG+.002*rv(u,v))/unit,0.,1.);
  }
  z+=w[u]=.22+a/((mask24&5)==5?2:1);
 }
 double c=0;int j=0;
 for(int u=0;u<N;u++){c+=w[u];while(j<4096&&(j+.5)*z<=4096*c)focus24[j++]=u;}
 while(j<4096)focus24[j++]=N-1;
}''')
for r in 'ra':
 a=f'int u=int((uint64_t(uint32_t({r}))*N)>>32);'
 change(a,f'int u=(mask24&5)?focus24[uint32_t({r})>>20]:'+a[6:])
change('swap(dead[i][j],dead[j][i]);','swap(dead[i][j],dead[j][i]);if(mask24&1)swap(odds[i][j],odds[j][i]);')
change('    if((iters&8191)==0)updateCoalitions','    if((mask24&5)&&!(iters&2047))aim24(s,scal);\n    if((iters&8191)==0)updateCoalitions')
change(' double nextMerge=.625;',' double nextMerge=.625,observed24=BEST_F,progress24=0;')
change('   layers=frac<.44?12:12;','''   if(mask24&2){
    if(!iters||BEST_F>observed24+1e-10)observed24=BEST_F,progress24=frac;
    layers=frac-progress24<.035?7:frac-progress24<.09?12:16;
   }else layers=12;''')
change('   anneal(cur,rng,TL*','''   mask24=N>=50?atoi(envs("TUNE","0")):0;
   if(mask24&1)posterior(cur.p);
   anneal(cur,rng,TL*''')
Path('target24.cpp').write_text(s)
