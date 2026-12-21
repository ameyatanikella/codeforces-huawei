from thin import *
def retrace(z=None):
 z=z or lean()
 z=one(z,'static bool retried;',inc('retrace')+'\nstatic bool retried;')
 z=one(z,' nextK=30;stepK=5;', ''' witness.mode=atoi(envs("MODE","1"));
 witness.width=atoi(envs("W","2"));
 witness.begin=atof(envs("FROM",".15"));witness.until=atof(envs("TO",".995"));
 nextK=atoi(envs("NEXT","26"));stepK=5;''')
 z=one(z,'   layers=frac<.44?', '''   witness.active=witness.mode&&frac>=witness.begin&&frac<witness.until;
   layers=frac<.44?''')
 z=one(z,'  tc=reply.entries(s,g,options,tc);','''  tc=reply.entries(s,g,options,tc);
  tc=witness.options(s,g,options,tc);''')
 z=one(z,'    turn(s,w,h,p);return true;', '''    int from[3]={s.at(L-1),s.p[C-1],s.p[D-1]},to[3]={s.p[L],s.p[C],s.at(D)};
    turn(s,w,h,p);witness.store(s,depth,from,to);return true;''')
 z=one(z,'   if(!m.type){turn(s,win,m,diff);}', '''   if(!m.type){
    if(witness.active&&(witness.mode&32)){
     int l=m.a,k=m.b,r=m.c;
     int a[3]={s.at(l-1),s.p[k-1],s.p[r]},b[3]={s.p[l],s.p[k],s.at(r+1)};
     turn(s,win,m,diff);witness.store(s,prevDepth+1,a,b);
    }else turn(s,win,m,diff);
   }''')
 return z
if __name__=='__main__':build('retrace',trial(retrace()))
