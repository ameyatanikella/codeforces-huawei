from thin import *
def tri0(z=None):
 z=z or lean()
 z=one(z,'static bool chainStep(',inc('tri')+'\nstatic bool chainStep(')
 z=one(z,'  tc=reply.entries(s,g,options,tc);','''  tc=tri.extra(s,g,options,tc,depth);
  tc=reply.entries(s,g,options,tc);''')
 z=one(z,' nextK=30;stepK=5;origin=.039;', ''' tri.mode=atoi(envs("MODE","0"));tri.top=atoi(envs("TOP","3"));tri.width=atoi(envs("WIDTH","3"));tri.limit=atoi(envs("REACH","12"));
 nextK=atoi(envs("NEXT","30"));stepK=atoi(envs("STEP","5"));origin=.039;''')
 z=one(z,'    if(i==j||i==k||k==j||i==j+1||used>=61)return;'.strip(), 'if(k<0||k>N||i==j||i==k||k==j||i==j+1||used>=61)return;')
 return z
if __name__=='__main__':build('tri',trial(tri0()))
