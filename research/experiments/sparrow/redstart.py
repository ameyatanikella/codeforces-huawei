"""Pace adaptations. The reference schedule uses a fixed fraction of
proposals. Normalize to estimated trials per agent, or feed back the
actual long-term movement or length of the current record drought."""
from loon import *
import sys,os
mark='    int changes=0;'
def pace(z,init,control):
 a=' double adjPace=0;\n'
 assert z.count(' long last=0;')==1 and z.count(mark)==1
 return z.replace(' long last=0;', ' long last=0;\n'+a+init+'\n').replace(mark,control+'\n'+mark)
def redstart():
 return pace(dunlin(),'', '''    if(mainPass&&shortlist&&frac>.036){
     double exposure=double(iters)/(N*frac);
     double offset=clamp(.30*log(11800./exposure),-.48,.31);
     adjPace+=.103*(offset-adjPace);
     target*=exp(adjPace);
    }''')
def scaup():
 return pace(dunlin(),''' int savedNext[505];
 double breadth0=0;
 for(int i=0;i<N;i++)savedNext[s.p[i]]=s.at(i+1);
''','''    if(mainPass&&shortlist){
     if(!(iters&131071)){
      int moved=0;
      for(int i=0;i<N;i++){
       int u=s.p[i],x=s.at(i+1);
       moved+=x!=savedNext[u];savedNext[u]=x;
      }
      double mobility=double(moved)/N;
      if(!breadth0)breadth0=mobility;
      double aim=clamp(breadth0,.18,.85)*exp(-1.03*frac);
      double ratio=clamp(log((aim+.055)/(mobility+.055)),-.8,.8);
      adjPace=clamp(.73*adjPace+.14*ratio,-.35,.35);
     }
     target*=exp(adjPace);
    }''')
def cuckoo():
 return pace(dunlin(),''' double standing=BEST_F;
 int idle=0;''','''    if(mainPass&&shortlist){
     if(BEST_F>standing+1.e-10){
      standing=BEST_F;idle=0;
     }else idle++;
     double quiet=clamp((double(idle)/(5.+25*frac))-.48,-.48,1.);
     double gain=.51*quiet*min(1.,max(0.,(.965-frac)*10.));
     adjPace+=.12*(gain-adjPace);target*=exp(adjPace);
    }''')
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z and 'adjPace' in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
