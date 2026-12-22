from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,w):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,w)
 h=(d/'inlay.inc').read_text().replace('CONF','int mode=0;' if live else 'static constexpr int mode='+str(m)+';')
 core='''if(mode&2)for(int v=0;v<N;v++){
    double t=credit(u,v),old=relief.rebate[u][v];
    double sign=(mode&32)?-.5:1.;
    double x=(mode&16)?.66:.30;
    if(mode&256)x=.13;
    double val=old+x*sign*(relief.strength*t-((mode&512)?0.:old));
    relief.rebate[u][v]=float(clamp(val,0.,relief.limit));
   }'''
 h=h.replace('POLICY',core if live or m&2 else '')
 slots={'DIAG':'ll sites=0,audited=0,offers=0,used=0,passed=0,rechecked=0,built=0;double millis=0;',
  'START':'++built;double then=elapsed();',
  'STOP':'millis+=1000*(elapsed()-then);',
  'VERIFY':'''if((mode&32768)&&!(++sites%73)){
      deltaBlock(s,m);
      if(m.dC!=charge||!precedenceBlock(s,m))abort();
      auto temp=s.p;rotate(temp.begin()+m.a,temp.begin()+m.b,temp.begin()+m.c+1);
      ll gi,ei;fullGEi(temp,gi,ei);
      if(fullCost(temp)-s.cost!=charge||gi-s.Gi!=m.dGi||ei-s.Ei!=m.dEi)abort();
      int v=i<N?s.p[i]:N;
      int actual=net+W[z][v]-W[u][v];
      double truth=(m.dGi*.001*s.invQG-m.dEi*2e-6)*inv-cost;
      if(abs(truth-actual)>7.0001)abort();
      if(i<N){
       int q=dest[v];if(q<(clamp(4096+net+W[z][v],0,8191)*L+tag))abort();
       if((q&511)>=N||((q>>9)&511)>=N)abort();
      }
      ++audited;
     }''',
  'REPLAY':'''++offers;
  if((mode&32768)&&!(offers%64)){
   Move m;m.a=min(j,g);m.b=g>j?k:j;m.c=max(g,k)-1;
   deltaBlock(s,m);
   auto p=s.p;rotate(p.begin()+m.a,p.begin()+m.b,p.begin()+m.c+1);
   auto it=find(p.begin(),p.end(),u);auto end=find(p.begin(),p.end(),z);
   if(it+1>=p.end()||it[1]!=y||end+1>=p.end()||end[1]!=v)abort();
   if(m.dC!=fullCost(p)-s.cost)abort();
   ll g2,e2;fullGEi(p,g2,e2);
   if(s.Gi+m.dGi!=g2||s.Ei+m.dEi!=e2)abort();
   ++rechecked;
  }'''}
 for k,w in slots.items():
  assert h.count(k)==1
  h=h.replace(k,w if live else '')
 sub('static bool retried;',h+'\nstatic bool retried;')
 sub('if(frac>=.12&&frac<.959)relief.update(s,frac);','if(frac>=.12&&frac<.959){relief.update(s,frac);inlay.update(s);}')
 if live or m&4:
  a='  if(z<low)g=k,low=z;'
  sub(a,'  if(inlay.mode&4)z-=.57*inlay.credit(x,y);\n'+a)
 if live or m&8:
  a='    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});'
  sub(a,a+'''
    if(inlay.mode&8){
     double q=max({inlay.credit(xi,yj),inlay.credit(xj,yk),inlay.credit(xk,yi)});
     opt+=((inlay.mode&32)?-.5:.5)*q;
    }''')
 if live or m&1:
  a='  tc=reply.entries(s,g,options,tc);'
  sub(a,a+('\n  int wasInlay=tc;'if live else '')+'\n  tc=inlay.propose(s,g,options,tc);')
 if live:
  sub(' propagateWindows();',' propagateWindows();inlay.mode=atoi(envs("MODE","0"));')
  sub('    reply.write(reply.record(s,h,g));','    inlay.passed+=t< -wasInlay;\n    reply.write(reply.record(s,h,g));')
  sub('     best=gain;more=h;remain=val;', '     inlay.used+=t< -wasInlay;best=gain;more=h;remain=val;')
  sub('purse.reset();closeWindows();','''auto &q=inlay;
 fprintf(stderr,"inlay %ld %ld %lld %lld %lld %lld %lld %lld %lld %.6f\\n",iters,accepted,q.sites,q.audited,q.offers,q.used,q.passed,q.rechecked,q.built,q.millis);
 purse.reset();closeWindows();''')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 for m in [1,2,3,5,7,11,15,19,130,257,515]:
  z=make(dunlin(),m);assert 'inlay.mode='not in z and 'abort();'not in z
 save('inlay',safe(make(dunlin())))
