from goshawk import *
def spark(z):
 z=z.replace('static int oldP=2,',(d/'spark.inc').read_text()+'\nstatic int oldP=2,')
 z=z.replace(' const double curve=0.11,',' spark.init();\n const double curve=0.11,')
 z=z.replace('   double frac=(t-start)*invDur;fraction=frac;', '   double frac=(t-start)*invDur;fraction=frac;spark.phase(frac);')
 z=z.replace('  extension=recovery/invT;', '  spark.used=false;extension=recovery/invT;')
 z=z.replace(' int id=0,x=s.pos[u],e=tableQ', ' u=spark.choose(s,u,r,false);\n int id=0,x=s.pos[u],e=tableQ')
 z=z.replace(' int i=s.pos[u]+1,e=tableQ', ' u=spark.choose(s,u,a,true);\n int i=s.pos[u]+1,e=tableQ')
 z=z.replace('    turn(s,w,h,p);return true;', '''    turn(s,w,h,p);
    if(!(spark.mode&262144))spark.changed(s,h);
    if(spark.mode&524288)for(int i=depth;i<=prevDepth;i++)for(int t=0;t<3;t++){
     spark.append(tails[i][t]);spark.append(heads[i][t]);
    }
    return true;''')
 z=z.replace('   tide.record(s);\n  }\n  else{', '''   if(!(spark.mode&1048576)&&!m.type)spark.changed(s,m);
   tide.record(s);
  }
  else{''')
 z=z.replace(' purse.reset();closeWindows();',' spark.show();purse.reset();closeWindows();')
 assert z.count('spark.choose')==2 and 'spark.changed(s,h)' in z and 'spark.changed(s,m)' in z
 return z
if __name__=='__main__':(b/'spark.cpp').write_text(spark(goshawk()))
