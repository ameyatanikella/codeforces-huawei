from shrike import *
def flare(z):
 z=z.replace('static int multiK,nShift;', (d/'flare.inc').read_text()+'\nstatic int multiK,nShift;')
 z=z.replace(' const double curve=0.11,',' flare.init();\n const double curve=0.11,')
 z=z.replace('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   flare.phase=frac;''')
 z=z.replace(' const int chance=8, GRate=256;', ' const int chance=flare.mode&1?13:flare.mode&2?5:8, GRate=256;')
 z=z.replace(' multiK=4;nShift=GAP;', ' multiK=flare.mode&4?2:flare.mode&8?7:4;nShift=GAP;')
 z=z.replace(' int j=s.pos[v];if(i==j||i-1==j)return false;', ''' int j=s.pos[v];if(i==j||i-1==j)return false;
 int mode=flare.mode;++flare.sampled;''')
 z=z.replace(' double th=1/invT,best=0;',''' double th=1/invT,best=0;
 double unit=.001+38*s.invQG;
 double threshold=-(mode&16?.08:mode&32?.67:.30)*unit;
 bool fallback=flare.phase>(mode&64?.27:mode&128?.55:.035)&&flare.phase<.979;
 if((mode&256)&&(e>>16))fallback=false;
 if((mode&512)&&!(e>>16))fallback=false;
 if((mode&1024)&&(a&256))fallback=false;
 if(mode&2048)fallback=false;
 best=fallback?threshold:0.;
 const auto margin=[&](int a,int b,uint32_t q){
  return a==N||b==N?0.:res[a]+bid[b]-(q&524287)*scale+(q>>19)*.000002;
 };
 double link=margin(u,v,l);
 int fresh=0;''')
 z=z.replace('  int w=k+(side?t:-t);','''  if((mode&4096)&&t==(multiK+1)/2){
   side=!side;
   mn=i<j?(side?j+1:0):j+1;mx=i<j?(side?N:i-1):i-1;
   if(mn>mx)break;
   k=side?min(mx,j+1):max(mn,i-1);
  }
  int step=(mode&4096)&&t>=(multiK+1)/2?t-(multiK+1)/2:t;
  int w=k+(side?step:-step);''')
 z=z.replace('w=side?mn+t-1:mx-t+1;', 'w=side?mn+step-1:mx-step+1;')
 z=z.replace('  double coin=coins[b&4095]*th;', '''  if(t==5)b=r.next();
  double coin=coins[b&4095]*th;''')
 before='''  if(z>best){
   best=z;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
   break;
  }'''
 after='''  if(z>0.){
   double merit=z+unit*4;
   if(merit>best){
    best=merit;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;fresh=1;
   }
   if(!(mode&8192))break;
  }else if(fallback&&!fresh&&z+unit*1.62>best){
   double z1=margin(y,d,junction[y][d]),z2=margin(o,x,junction[o][x]);
   double h0=max({link,z1,z2});
   double key=z+(mode&16384?.48:mode&32768?1.:.79)*h0;
   if(mode&65536)key+=coin;
   if(mode&131072)key-=.65*coin;
   if(mode&262144)key+=.36*(z1+z2+link-h0-min({link,z1,z2}));
   if(mode&524288){
    int l=min({i,j,w}),c=max({i,j,w}),k=i+j+w-l-c;
    if(WindowPenalty::distance(s.p[l],l+c-k)>6||WindowPenalty::distance(s.p[k],l)>6)key-=2.*unit;
   }
   if(key>best){
    best=key;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
   }
  }'''
 assert before in z
 z=z.replace(before,after).replace(' k=kept;\n m.a=min({i,j,k});',''' k=kept;flare.good+=fresh;flare.spare+=!fresh;
 m.a=min({i,j,k});''')
 z=z.replace(' purse.reset();closeWindows();',' flare.show(iters,accepted);purse.reset();closeWindows();')
 assert 'flare.good' in z and 'flare.mode&4?' in z and 'flare.phase=frac' in z
 return z
if __name__=='__main__':
 (b/'flare.cpp').write_text(flare(efficient(hawk())))
 (b/'flash.cpp').write_text(flare(hawk()))
