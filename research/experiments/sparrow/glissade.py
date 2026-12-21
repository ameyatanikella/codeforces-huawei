"""Draw a full route conditional on ordered anchors. Keep the incumbent
on the exact objective; the soft objective only governs the ongoing walk."""
from skylift import *
def buildpart(m=None,standalone=False):
 live=m is None
 h=(d/'glissade.inc').read_text()
 if live and not standalone:
  h=h.replace('AUDITDATA','long calls=0,taken=0,records=0,diffs=0,debts=0;double spent=0,gains=0;')
  h=h.replace('BEFORE','''++taken;double before=BEST_F;
  for(int i=0;i<N;i++){
   int u=p[i];diffs+=s.at(s.pos[u]+1)!=(i==N-1?-1:p[i+1]);
   if(w.distance(u,i)>8)abort();
  }''').replace('AFTER','''debts+=w.total>0;
  for(int i=0;i<N;i++)for(int x:pred[s.p[i]])if(s.pos[x]>=i)abort();
  if(BEST_F>before){records++;gains+=100*(exp(BEST_F)-exp(before))/U;}
  if(!w.total&&(!validOrder(p)||fabs(s.F()-scoreF(p))>1.e-8))abort();''')
 else:
  if not live:h=h.replace('int mode=0;',f'static constexpr int mode={m};')
  h=h.replace('AUDITDATA','').replace('BEFORE','').replace('AFTER','')
 z=body(h,'',live)
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 sub('e[x][y]=sv(a,b)*s.invQG-.002*rv(a,b);','e[x][y]=sv(a,b)*s.invQG-.002*rv(a,b)+extra(a,b);')
 sub('if(y>best)best=y,pf=a;','mix(y,a,best,pf);')
 sub('b.l<=len[m]&&len[m]<=b.h', 'b.l-8<=len[m]&&len[m]<=b.h+8')
 sub('if(pf>=0)best-=cash[m]*b.p*(price*INV_B);','''if(pf>=0){
       best-=cash[m]*b.p*(price*INV_B);
       if(len[m]<b.l||len[m]>b.h){
        for(int i=0;i<b.n;i++){
         int u=s.p[b.at+i];best-=fee*window->multiplier[u]*window->distance(u,len[m]+i);
        }
       }
      }''')
 return z
def insert(z,m=None):
 live=m is None
 h=buildpart(m)
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 sub('struct Filter{',h+'\nstruct Filter{')
 call='''   if(soft&&(skylift.mode&1)&&frac>=skylift.next&&frac<(skylift.mode&1024?.72:.962)){
    skylift.next+=skylift.mode&64?.012:.036;
    TIME
    if(skylift.visit(s,win,invT,price,pressure,deadline)){
     ++accepted;tide.record(s);
    }
    END
   }
'''
 if live:
  sub(' propagateWindows();',' propagateWindows();skylift.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''auto&lift=skylift;
 fprintf(stderr,"glide %ld %ld %ld %ld %ld %ld %ld %.8f %.8f\\n",iters,accepted,lift.calls,lift.taken,lift.records,lift.diffs,lift.debts,lift.spent,lift.gains);
 purse.reset();closeWindows();''')
 call=call.replace('TIME','double then=elapsed();++skylift.calls;'if live else '').replace('END','skylift.spent+=elapsed()-then;'if live else '')
 sub('   if(mainPass&&shortlist&&frac>=.08+memory0.seen',call+'   if(mainPass&&shortlist&&frac>=.08+memory0.seen')
 return z
if __name__=='__main__':
 z=insert(gallinule())
 assert z.count('{')==z.count('}')
 print(len(z))
 save('glissade',z)
