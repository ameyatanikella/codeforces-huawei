from chronicle import *
def shelf(z,arm=None):
 # Maintain three time scales without changing the memory layout.
 z=chron(z)
 z=z.replace('static int scene;', 'static int scene;\nstatic int variation;')
 z=z.replace('scene=atoi(envs("MODE","1"));','variation=atoi(envs("MODE","1"));scene=variation&127;')
 z=z.replace(' double nextMerge=.625;', ''' long nextSave=4096;
 int early=0,mid=0,late=0;
 double nextMerge=.625;''')
 old='''if((iters&(scene&16?32767:scene&32?524287:131071))==0){
      recent.save(peak);chronicle.index();'''
 assert old in z
 z=z.replace(old,'''if(iters>=nextSave){
      int period=scene&16?32768:scene&32?65536:131072;
      if(variation&128)period=frac<.24?131072:frac<.68?65536:32768;
      if(variation&256)period=frac<.24?32768:frac<.68?65536:131072;
      if((variation&512)&&recent.count==16){
       period=32768;
       if(!(early%8))recent.slot=12+(late++&3);
       else if(!(early%2))recent.slot=6+mid++%6;
       else recent.slot=early/2%6;
      }
      if(variation&1024)period=clamp(int(1600000./max(1.,(accepted-last)/12.)),8192,131072);
      early++;nextSave=iters+period;
      recent.save(peak);chronicle.index();''')
 z=z.replace('  int each=opt&8?4:2;', '  int each=opt&8?4:2;')
 # Give an edge a small provisional bonus if it matches a previous path.
 z=z.replace('    gain+=min(ceiling,weightR*opt);','''    gain+=min(ceiling,weightR*opt);
    if(t<0&&(variation&2048))gain+=.5*extension;''')
 z=z.replace('    bound=max(bound,(branch?second:best)-ceiling);','    bound=max(bound,(branch?second:best)-ceiling-((variation&2048)?.5*extension:0.));')
 # Draw depth-limited links from the bank, then fill with fresh options.
 z=z.replace('  if((scene&2)&&tc)trials=max(8,trials-2*tc);','''  if((scene&2)&&tc)trials=max(8,trials-2*tc);
  if((variation&4096)&&tc)trials=max(14,trials-8);
  if((variation&8192)&&depth)trials+=18;''')
 z=z.replace('if(m.type||fraction<pivot)return;', 'if(m.type||fraction<pivot)return;')
 z=z.replace('  extension=recovery/invT;', '''  extension=recovery/invT;
  if(variation&16384)oldP=fraction<.24?2:fraction<.6?4:6;
  if(variation&32768)oldP=fraction<.5?4:2;''')
 z=z.replace('    double grant=coin*(lose+fraction*fraction*ramp);', '''    double grant=coin*(lose+fraction*fraction*ramp);
    if(variation&65536)grant*=.68;''')
 return z
if __name__=='__main__':(b/'shelf.cpp').write_text(shelf(s))
