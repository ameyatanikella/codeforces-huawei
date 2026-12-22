"""Match a second requested arc before considering a repair rotation."""
from workshop import *
def weave(z,m=None):
 live=m is None
 def repl(a,h):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,h)
 c='static bool retried;'
 repl(c,('static int stitch;static ll asks,hits,twins,closes,checks,settled;' if live else f'static constexpr int stitch={m};')+'\n'+c)
 if live:
  repl(' propagateWindows();',' propagateWindows();stitch=atoi(envs("MODE","0"));')
  repl('purse.reset();closeWindows();','''fprintf(stderr,"stitch %ld %ld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,asks,hits,twins,closes,checks,settled);purse.reset();closeWindows();''')
  repl('  Move more,backup;int arg1=N,arg2=N;', '  bool savedDouble=false;Move more,backup;int arg1=N,arg2=N;')
  repl('   best=gain;more=h;remain=val;', '   best=gain;more=h;remain=val;savedDouble=paired;')
  repl('  if(more.b){','  if(more.b){settled+=savedDouble;')
  repl('    reply.write(reply.record(s,h,g));','    closes+=paired;reply.write(reply.record(s,h,g));')
 a='''   for(int side=0;side<(t<0?1:2);side++){
    int k=t<0?options[~t].k:side?k1:k0;'''
 h='''   // In addition to i -> j, request xj -> head(k) or tail(k)
   // -> yi. Try successors of xj and predecessors of yi. The third
   // cut must close a single path in the current route.
   int extra[2],nx=0;
   bool replace0=stitch&2;
   if(stitch&&t>=0&&(replace0?gap==2:(gap==1&&t<(stitch&4?18:6)))){
    int depth0=stitch&8?1:stitch&16?6:3;
    for(int r=0;r<2;r++){
     int row=r?yi:xj;
     if(row==N||(stitch&(r?32:64)))continue;
     COUNTASK
     int n0=min(depth0,r?nr[row]:PREFN[row]);
     for(int c=0;c<n0;c++){
      int d=r?1+s.pos[invQ[row][c]]:s.pos[PREF[row*24+c]&65535];
      if(d==i||d==j||((i>j)!=(a<d&&d<b)))continue;
      if(d==k0||d==k1||(nx&&d==extra[0]))continue;
      if((stitch&128)&&min(abs(d-a),abs(d-b))>18)continue;
      if((stitch&256)&&min(abs(d-a),abs(d-b))<3)continue;
      extra[nx++]=d;break;
     }
    }
    COUNTHIT
   }
   for(int side=0;side<(t<0?1:replace0?2:2+nx);side++){
    bool paired=side<nx;
    int k=paired?extra[side]:t<0?options[~t].k:((replace0?side:side-nx)?k1:k0);'''
 h=h.replace('COUNTASK','++asks;'if live else '').replace('COUNTHIT','hits+=nx;twins+=nx==2;'if live else '')
 repl(a,h)
 if live:
  c='    h.dC=(s.PO[k]-po)*P2-(s.PP[k]-pp)*O2;'
  repl(c,c+'''
    if(paired&&(stitch&32768)&&!(asks&63)){
     if(L<0||D>N||L>=C||C>=D)abort();
     Move y=h;deltaBlock(s,y);
     if(y.dGi!=h.dGi||y.dEi!=h.dEi||y.dC!=h.dC)abort();
     auto p=s.p;
     rotate(p.begin()+L,p.begin()+C,p.begin()+D);
     ll ug,ue;fullGEi(p,ug,ue);
     if(ug!=s.Gi+h.dGi||ue!=s.Ei+h.dEi||fullCost(p)!=s.cost+h.dC)abort();
     ++checks;
    }''')
 return z
if __name__=='__main__':
 save('stitch',safe(weave(dunlin())))
