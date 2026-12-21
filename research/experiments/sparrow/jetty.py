from basin import *
def jetty(z):
 z=basin(z)
 def swap0(x,y):
  nonlocal z
  assert z.count(x)==1,x
  z=z.replace(x,y)
 swap0('static int oldP=2,GAP=6,coalP=3;', (d/'jetty.inc').read_text()+'\nstatic int oldP=2,GAP=6,coalP=3;')
 swap0(' basin.init(atoi(envs("MODE","0")));',' jetty.init();basin.init(jetty.mode&524288?0:jetty.mode&1048576?513:1);')
 swap0(' double nextBasin=basin.mode&8388608?.025:basin.mode&16777216?.48:.189;', ' double nextBasin=jetty.mode&2097152?.04:jetty.mode&4194304?.46:.184;')
 swap0('   if(soft&&frac>=nextBasin&&frac<.88){', '   if(soft&&frac<.925&&basin.spent<deadline*.053&&(frac>=nextBasin||(basin.active&&basin.reverse!=mirrored))){')
 swap0('nextBasin=frac+(basin.mode&33554432?.267:basin.mode&67108864?.13:2.);','nextBasin=frac+(jetty.mode&8388608?.061:jetty.mode&16777216?1.:.134);')
 swap0('    basin.solve(s);','    basin.solve(s);jetty.refresh(s);')
 swap0('  if(basin.active&&!(basin.mode&131072))value+=','  if(basin.active&&(jettyBlend&33554432))value+=')
 swap0('   if(basin.active&&!(basin.mode&2097152))x+=','   if(basin.active&&(jettyBlend&67108864))x+=')
 swap0('struct Basin{','static int jettyBlend;\nstruct Basin{')
 swap0(' jetty.init();basin.init(', ' jetty.init();jettyBlend=jetty.mode;basin.init(')
 swap0(' int id=0,x=s.pos[u],e=tableQ[u][(r>>35)&31];', ' int id=0,e=tableQ[u][(r>>35)&31];\n bool source=jetty.draw(s,u,e,r,false);int x=s.pos[u];')
 swap0(' if(int((r>>47)&7)<oldP&&recent.count>=4){', ' if(!source&&int((r>>47)&7)<oldP&&recent.count>=4){')
 swap0(' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;', ' int e=tableQ[u][a>>35&31];\n bool source=jetty.draw(s,u,e,a,true);int i=s.pos[u]+1,v=e&65535;')
 swap0(' if(int(a>>46&7)<oldP&&recent.count>=4){',' if(!source&&int(a>>46&7)<oldP&&recent.count>=4){')
 swap0('  Move m;\n  double carry=-1;', '  jetty.chosen=false;Move m;\n  double carry=-1;')
 swap0('if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){\n      if(jetty.chosen)++jetty.hits;')
 swap0('  accepted++;\n  if(!win.total', '  accepted++;if(jetty.chosen)++jetty.hits;\n  if(!win.total')
 swap0('basin.show(iters,accepted);','jetty.show(iters,accepted);')
 return z
if __name__=='__main__':(b/'jetty.cpp').write_text(jetty(falcon()))
