from common import *
def build():
 z=base()
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static int multiK,nShift;', '''struct Pledge{
 int code;
 bool pending=false;
 long trials=0,dropped=0,proposal=0,attempt=0,closed=0;
} pledge;
static int multiK,nShift;''')
 sub(' double th=1/invT,best=0;',''' double th=1/invT,best=0;
 ++pledge.trials;
 int opt=pledge.code;
 double unit=.001+38*min(.01,s.invQG);
 bool enabled=opt&&(opt&128?!(a&1):true);
 double low=-(opt&8?.07:opt&16?.46:.22)*unit;
 double hold=low;''')
 sub('''  if(z>best){
   best=z;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
   break;
  }
  b>>=12;''','''  if(z>best){
   best=z;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
   break;
  }
  if(enabled&&z>low-(opt&1?0.:.85*unit)){
   double value=z;
   if(!(opt&1)){
    auto priceLoss=[&](int a,int b){
     if(a==N||b==N)return 0.;
     unsigned e=junction[a][b];
     return res[a]+bid[b]-(e&524287)*scale+(e>>19)*.000002;
    };
    double loss=max(priceLoss(y,d),priceLoss(o,x));
    if(opt&2)loss=max(loss,priceLoss(u,v));
    double freed=(opt&4?.88:.64)*loss;
    if(opt&32)freed-=.45*min(priceLoss(y,d),priceLoss(o,x));
    value+=min(.85*unit,freed);
   }
   if(value>hold){
    hold=value;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
    if(opt&64)break;
   }
  }
  b>>=12;''')
 sub(' if(kept<0)return false;\n k=kept;', ''' if(kept<0){++pledge.dropped;return false;}
 if(best==0)pledge.pending=true,++pledge.proposal;
 k=kept;''')
 sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  pledge.code=atoi(envs("STUDY","0"));
  recent.count=''')
 sub('  extension=recovery/invT;','  pledge.pending=false;extension=recovery/invT;')
 sub('     prevDepth=fraction>=origin?layers:0;', '''     pledge.attempt+=pledge.pending;
     prevDepth=fraction>=origin?layers:0;''')
 sub('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      pledge.closed+=pledge.pending;''')
 sub('purse.reset();closeWindows();',r''' fprintf(stderr,"pledge %ld %ld %ld %ld %ld %ld\n",iters,pledge.trials,pledge.dropped,pledge.proposal,pledge.attempt,pledge.closed);
 purse.reset();closeWindows();''')
 return z
def stats(tag,ns):
 d=read([tag])
 for t in ns:
  rows=[list(map(float,(g/u/(c+'_'+t+'.log')).read_text().split()[1:]))for u,c in d]
  v=list(map(st.mean,zip(*rows)))
  print(t,'steps %.2f offered %.0fk rescued %.1fk closed %.1fk hit %.1f%%'%(v[0]/1e6,v[3]/1e3,v[4]/1e3,v[5]/1e3,100*v[5]/max(1,v[4])))
if __name__=='__main__':
 n='lkpledge';write(n,build());cc(n)
 ns=[n+':'+str(v)for v in [0,1,9,17,2,4,8,12,32,64,128]]
 trial('lkpledge_a','arena2',1,ns+['judge403035776','pathlk07'],2.68,2437641)
 stats('lkpledge_a',ns);report(['lkpledge_a'])
