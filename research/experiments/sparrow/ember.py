from aim import *
def ember(z):
 z=z.replace('static void anneal(', (d/'ember.inc').read_text()+'\nstatic void anneal(')
 a=z.index('static void anneal(');e=z.index('// A beam over',a)
 q=z[a:e]
 q=q.replace(' for(;;iters++){', ' emer: ember.mark(s,0.);double recorded=0;\n for(;;iters++){'.replace('emer: ',''))
 q=q.replace('  if((iters&255)==0){','''  if(fraction<.21&&accepted>recorded){recorded=accepted;ember.mark(s,fraction);}
  if((iters&255)==0){''')
 z=z[:a]+q+z[e:]
 z=z.replace(' const vector<int>&out=',' ember.finish(BEST);\n const vector<int>&out=')
 assert z.count('ember.mark')==2 and z.count('ember.finish')==1
 return z
if __name__=='__main__':(b/'ember.cpp').write_text(ember(direct(linnet(),7)))
