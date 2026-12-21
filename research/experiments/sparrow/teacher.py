from talon import *
def teacher(z):
 z=z.replace('static void anneal(', (d/'teacher.inc').read_text()+'\nstatic void anneal(')
 z=z.replace('const double curve=0.11','teacher.start();\n const double curve=0.11')
 z=z.replace('    double grant=coin*(lose+fraction*fraction*ramp);','''    double grant=coin*(lose+fraction*fraction*ramp);
    if((teacher.aux.next()&255)==0){int res0=teacher.tryRoot(s,win,m,coin,price,pressure,d,fraction,fraction>=origin?layers:0,bump,grant,invT,iters,freq,int((rng.s>>34)&15)<freq);
     if(res0==1){++accepted;if(!win.total)offerBest(s);}
     if(res0!=-1)return;
    }''')
 z=z.replace('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   if(!(iters&4095))teacher.clear(s,iters);''')
 z=z.replace(' purse.reset();closeWindows();',' teacher.clear(s,iters,true);purse.reset();closeWindows();')
 assert z.count('teacher.clear(')==2 and 'teacher.tryRoot(s,win' in z
 return z
if __name__=='__main__':(b/'teacher.cpp').write_text(teacher(talon(swift(rook()))))
