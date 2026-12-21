from talon import *
from lark import lark
def early(z):
 assert 'origin=.34;' in z
 return z.replace('origin=.34;','origin=.12;')
def hawk():return early(talon(swift(rook())))
def changes(z):
 z=z.replace('static int prevDepth;', 'static int study;static int prevDepth;')
 z=z.replace(' nextK=30;stepK=5;origin=.12;', ''' study=atoi(envs("MODE","0"));
 nextK=30;stepK=5;origin=study&1?.015:study&2?.058:study&4?.19:study&8?.28:.12;
 if(study&16)layers=7;
 if(study&32)layers=17;''')
 z=z.replace('  if(z<low)g=k,low=z;', '''  if(study&64&&k!=cuts[0]&&k!=cuts[1]&&k!=cuts[2])z+=.09*scal;
  if(z<low)g=k,low=z;''')
 z=z.replace('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   if(study&128)layers=frac<.45?5:13;
   if(study&256)layers=frac<.48?14:7;
   if(study&512)limitR=.30+frac*.38;
   if(study&1024)recovery=3.25;
   if(study&2048)recovery=1.7+2.*frac;
   if(study&4096)nextK=frac<.41?18:32;
   if(study&8192)nextK=frac<.41?40:22;''')
 return z
if __name__=='__main__':
 z=hawk()
 ship('hawk',z,335)
 (b/'dive.cpp').write_text(changes(z))
 (b/'swiftlet.cpp').write_text(early(talon(lark())))
