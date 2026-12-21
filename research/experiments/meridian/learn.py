"""Continuation credit based on branchsample logistic coefficients, rounded.
The rank estimates likelihood only. A legal install still requires the
full objective change, hard budget, order and cumulative window charges.
"""
from north import *
def learn(z,mode=None):
 z=replace(z,'struct Memo{','''struct Ranker{
 int mode=0;
 double origin=0,blend=0,first=0;
 void init(int m){
  mode=m;
  blend=mode&256?0.:mode&4?.48:1.;
  origin=mode&8?0.:mode&16?.155:.078;
  first=mode&128?.33:mode&512?.72:0.;
 }
} rank0;
struct Memo{''')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n rank0.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'''    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});
    gain+=min(ceiling,weightR*opt);''','''    double wa=weak(xi,yj),wb=weak(xj,yk),wc=weak(xk,yi);
    double opt=max({wa,wb,wc});
    double earned=weightR*opt;
    if(rank0.blend){
     double med=wa+wb+wc-opt-min({wa,wb,wc});
     double pred=0.;
     double price0=price*INV_B*h.dC;
     int t=rank0.mode;
     if(t&64)pred=.27*opt-.064*med+.17*min({wa,wb,wc});
     else{
      if(relief.strength){
       wa-=relief.rebate[xi][yj];wb-=relief.rebate[xj][yk];wc-=relief.rebate[xk][yi];
      }
      double high=max({wa,wb,wc});
      if(t&2){
       double remove=max({weak(xi,yi),weak(xj,yj),weak(xk,yk)});
       pred=.236*opt-.025*med-.127*remove+.241*high-.092*bonus-.008*price0
            +.021*scal*((D-L<=4)-int(C-L==1||D-C==1));
      }else{
       double middle=wa+wb+wc-high-min({wa,wb,wc});
       pred=t&1?-.03*opt+.052*med+.586*high-.175*middle-.043*pressure*p-.014*price0+.039*bonus:
                  .118*opt+.043*med+.344*high-.175*middle-.009*price0+.019*bonus;
      }
     }
     earned+=rank0.blend*(pred+rank0.origin*scal-earned);
    }
    gain+=min(ceiling,earned);''')
 z=replace(z,'    if(tick-dead[x][y]<timeoutR)gain-=caution*scal;', '    if(tick-dead[x][y]<timeoutR)gain-=(rank0.mode&32?caution:.18)*scal;')
 z=replace(z,'  bool accept=key>=boundary;', '''  if(rank0.first){
   double adjusted=h;
   if(relief.strength){
    auto back=[&](int i,int j){return i<0||j>=N?0.:relief.rebate[s.p[i]][s.p[j]]/scal;};
    adjusted=max({d0-back(a-1,b),d1-back(b-1,c),d2-back(c-1,a)});
   }
   double tip=relief.add(s,m)/scal;
   double merit=q-.55*bump/scal-.41*h-.215*g+.295*max({p0,p1,p2})+1.255*adjusted
       +.14*m.dC*price*INV_B/scal+.28*tip+.131*(c-a<=4)+.071*(b-a==1||c-b==1)
       -.09*(tick-dead[s.p[a]][s.p[c-1]]<timeoutR);
   key+=rank0.first*(merit-.95-key);
  }
  bool accept=key>=boundary;''')
 return z.replace('limitR=.50;','limitR=.34;')
if __name__=='__main__':
 from cpu import cpumany
 from crossing import audit
 z={'learn':learn(kagu()),'learnN':learn(corrected(source(),1))}
 if len(sys.argv)>1:
  cpumany(z)
  many({k+'Aud':audit(replace(v,'struct Filter{','static int debt=0;\nstruct Filter{'))for k,v in z.items()})
 else:print({k:len(v)for k,v in z.items()})
