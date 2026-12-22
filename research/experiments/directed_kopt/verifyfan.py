from pack2 import *
from replaylink import data
def withfan(z,mode=17):
 # Deliberately keep the fan's draw attached to the same triple of cuts.
 # The old logic only returns it for the first outright winner.
 assert mode in (17,2)
 z=z.replace(' double th=1/invT,best=0;', ''' double th=1/invT;
 // Preserve a promising unfinished exchange if no single rotation wins.
 // It enters the normal acceptance and recursive repair checks.
 double unit=.001+38*min(.01,s.invQG);
 double best=-.46*unit;''')
 if mode==2:
  z=z.replace('best=-.46*unit','best=-.22*unit')
  extra='''  if(z<=-1.07*unit){b>>=12;continue;}
  double value=z;
  if(z<=0){
   auto loss=[&](int i,int j){
    if(i==N||j==N)return 0.;
    unsigned e=junction[i][j];
    return res[i]+bid[j]-(e&524287)*scale+(e>>19)*.000002;
   };
   value+=min(.85*unit,.64*max({loss(y,d),loss(o,x),loss(u,v)}));
  }
'''
 else:extra='  double value=z;\n'
 old='''  if(z>best){
   best=z;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
   break;
  }
  b>>=12;'''
 assert z.count(old)==1
 return z.replace(old,extra+'''  if(z>0||value>best){
   best=value;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
   if(z>0)break;
  }
  b>>=12;''')
batch={'pathlk15':withfan(base()),'pathlk16':withfan(base(),2)}
if __name__=='__main__':
 publish(batch,66290)
 tags=[]
 for tag,group,tl,seed in [('lkfan_b','arena1',3.2,664381),('lkfan_c','arena4',3.54,1123519)]:
  trial(tag,group,1,list(batch)+['judge403035776','pathlk07'],tl,seed)
  tags.append(tag);report(tags,list(batch)+['pathlk07']);data(tags,list(batch))
