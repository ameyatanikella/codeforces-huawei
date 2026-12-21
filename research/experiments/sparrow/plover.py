"""Test whether the rarely used exchange mechanisms are necessary.
Keep the control schedule and seed for the untouched part of each run."""
from aim import *
def ablate(z):
 z=z.replace(' const double curve=0.11,',' int ablate=atoi(envs("MODE","0"));\n const double curve=0.11,')
 z=z.replace('   if(soft&&frac>=archStart', '   if(!(ablate&2)&&soft&&frac>=archStart')
 z=z.replace('   if(soft&&dual.mode', '   if(!(ablate&4)&&soft&&dual.mode')
 z=z.replace('  if(shortlist&&iters%GRate==0){','  if(!(ablate&1)&&shortlist&&iters%GRate==0){')
 z=z.replace('   chance=frac<.42?10:13;', '''   chance=frac<.42?10:13;
   if(ablate&8)chance=frac<.2?12:16;
   if(ablate&16)chance=frac<.2?10:8;
   if(ablate&32)chance=frac<.2?7:15;
   if(ablate&64)oldP=frac<.2?0:frac<.65?2:4;
   if(ablate&128)oldP=frac<.5?1:frac<.85?3:5;
   if(ablate&256)oldP=frac<.2?0:1;
   if(ablate&512)oldP=frac<.2?2:0;
   if(ablate&1024)oldP=frac<.2?3:1;
   if(ablate&2048)oldP=frac<.2?0:5;
   if(ablate&4096)oldP=frac<.2?0:2;
   if(ablate&8192)freq0=frac<.2?13:16;
   if(ablate&16384)freq0=frac<.2?15:14;
   if(ablate&32768)freq0=16;
   if(ablate&65536)freq0=frac<.25?12:15;
   if(ablate&131072)activeP=frac<.2?3:7;
   if(ablate&262144)activeP=frac<.2?5:1;''')
 z=z.replace(' int chance=8,GRate=1024;', ' int freq0=15,chance=8,GRate=1024;')
 z=z.replace('shortlist && int((rng.s>>60))<15','shortlist && int((rng.s>>60))<freq0')
 z=z.replace('purse.reset();closeWindows();','fprintf(stderr,"plover %ld %ld\\n",iters,accepted);purse.reset();closeWindows();')
 for q in ['<freq0','int freq0','ablate&4)','ablate&2)','ablate&1)','ablate&8)']:assert q in z,q
 return z
if __name__=='__main__':(b/'plover.cpp').write_text(ablate(direct(linnet(),7)))
