from ship import *
def scaleHistory(z):
 return z.replace(' double nextMerge=.625;', ''' int stamp0=0,mid0=0,late0=0;
 double nextMerge=.625;''').replace('''if((iters&(131071))==0){
      recent.save(peak);''','''if((iters&(chronicle.active?32767:131071))==0){
      // Use three rates for the archive. Older links persist across many updates.
      if(chronicle.active&&recent.count==16){
       if(!(stamp0%8))recent.slot=12+late0++%4;
       else if(!(stamp0%2))recent.slot=6+mid0++%6;
       else recent.slot=stamp0/2%6;
      }
      stamp0++;
      recent.save(peak);''')
def activate(z):
 z=z.replace('int parent[505][16],slot=0;', 'int parent[505][16],slot=0;bool active=false;').replace('if(recent.count<4)return 0;', 'if(!active||recent.count<4)return 0;')
 z=z.replace('   double cutoff=N>=150', '   chronicle.active=mobility>.26*N*N&&M<2*N;\n   double cutoff=N>=150')
 return z
def rook():
 z=scaleHistory(activate(chronrelease(diet(s),5)))
 assert 'late0++' in z
 return z
if __name__=='__main__':ship('rook',rook(),220)
