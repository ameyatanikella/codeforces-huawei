from build import *
def chron(s,arm=None):
 s=s.replace('static bool retried;', (d/'chronicle.inc').read_text()+'\nstatic bool retried;\nstatic '+('int scene;'if arm==None else f'constexpr int scene={arm};'))
 if arm==None:s=s.replace(' if(heat>.5&&N>=50)edgePrices', ' scene=atoi(envs("MODE","1"));\n if(heat>.5&&N>=50)edgePrices')
 s=s.replace('mirror(s,win,shortlist);','mirror(s,win,shortlist);chronicle.index();')
 s=s.replace('    if(mainPass&&(iters&4095)==0){', '''    if(mainPass&&(iters&4095)==0){''')
 s=s.replace('if((iters&131071)==0){\n      recent.save(peak);', '''if((iters&(scene&16?32767:scene&32?524287:131071))==0){
      recent.save(peak);chronicle.index();''')
 s=s.replace('oldP=4;GAP=6;','oldP=scene&64?6:4;GAP=6;')
 s=s.replace('  for(int t=0;t<trials;t+=2){','''  Chronicle::Trio options[32];int tc=scene&1?chronicle.moves(s,g,options,scene):0;
  if((scene&2)&&tc)trials=max(8,trials-2*tc);
  for(int t=-tc;t<trials;t+=t<0?1:2){''')
 s=s.replace('   if(i==j||i==j+1)continue;\n   int a=min(i,j),b=max(i,j);','''   if(t<0)i=options[~t].i,j=options[~t].j,z0=0,len=1;
   if(i==j||i==j+1)continue;
   int a=min(i,j),b=max(i,j);''')
 s=s.replace('   for(int side=0;side<2;side++){\n    int k=side?k1:k0;', '''   for(int side=0;side<(t<0?1:2);side++){
    int k=t<0?options[~t].k:side?k1:k0;''')
 return s
if __name__=='__main__':(b/'chronicle.cpp').write_text(chron(s))
