from pathlib import Path
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace('static bool altered;', '''// Retain a population of high scoring legal paths and track incumbent arcs.
static int owner[505],belief[505],support[505],scheme0;
static bool altered;''')
s=s.replace('  BEST=s;', '''  BEST=s;
  for(int i=0;i<N;i++)owner[s.p[i]]=s.at(i+1);''')
s=s.replace(' flip(s);flip(BEST);w.init(s);', ''' flip(s);flip(BEST);w.init(s);
 for(int i=0;i<N;i++)owner[BEST.p[i]]=BEST.at(i+1);
 fill_n(support,N,0);''')
s=s.replace(' double reflect=.45;', ''' double reflect=.45;
 scheme0=atoi(envs("MODE","1"));
 double last=.0;'''.replace('double last=.0;', 'double traceAt=.41;'))
s=s.replace('   if(mainPass&&shortlist&&frac>=.08+', '''   if(soft&&frac>=traceAt){
    traceAt=frac+.004;
    for(int u=0;u<N;u++){
     int a=s.at(s.pos[u]+1);
     if(belief[u]==a)support[u]=min(32,support[u]+1);
     else if((support[u]-=3)<=0)belief[u]=a,support[u]=1;
    }
   }
   if(mainPass&&shortlist&&frac>=.08+''')
s=s.replace('  v=recent.next[u][id];', '''  v=recent.next[u][id];
  if(support[u]&&(r>>42&1)){
   int z=r>>52&1?owner[u]:belief[u];
   if(z>=0&&s.at(x+1)!=z)v=z;
  }''')
s=s.replace('  int trials=span?nextK:0;', '''  int trials=span?nextK:0;
  int guide=support[u]&&owner[u]>=0&&owner[u]!=v?owner[u]:-1;
  if(guide>=0)trials+=4;''')
s=s.replace('   if(z<limit)j=s.pos[PREF[u*24+z]&65535];', '''   if(guide>=0&&t<4)j=s.pos[guide];
   else if(z<limit)j=s.pos[PREF[u*24+z]&65535];''')
s=s.replace('   if(++z0==span)z0=0,++len;', '''   if(guide>=0&&t<4)gap=t/2+1;
   else if(++z0==span)z0=0,++len;''')
s=s.replace('    gain+=min(ceiling,weightR*opt);','''    gain+=min(ceiling,weightR*opt);
    if(scheme0!=1&&depth){
     auto bias=[](int x,int y){
      if(x==N||y==N||!support[x])return 0.;
      return (owner[x]==y?1.:0.)+(belief[x]==y?support[x]/32.:0.);
     };
     double bonus=bias(xi,yj)+bias(xj,yk)+bias(xk,yi);
     gain+=scal*(scheme0==2?.065:scheme0==3?-.052:.16)*bonus;
    }''')
Path('bin/crest914/echo.cpp').write_text(s)
