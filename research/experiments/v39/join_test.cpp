#define USE_DRIVER
#include "../v36/audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();
 for(double &v:shock)v=-log(-log((.5+randomBits.range(65536))/65536.));
 int better=0,both=0,runs=0,partial=0;
 for(int n:{7,13,22,48,80,126,174,500}){
  for(int trial=0;trial<(n<100?70:30);trial++){
   State a=generateCase(n,trial%8,false);
   if(n<100&&(trial&1)==0)polish(a,1.e6);
   beam.width=(trial%4==0?64:trial%4==1?6:24);
   int l=randomBits.range(n/4+1),r=n-randomBits.range(n/4+1);
   int d=1+(r-l-1)/126;
   for(int i=l;i<r;i++)beam.brk[i]=(i-l+1)%d==0&&randomBits.range(5)!=0;
   if(trial==0&&n==126)l=0,r=n,fill_n(beam.brk,n,1);
   auto f=a,b=a,c=a;
   beam.scan(f,randomBits,l,r,false,1.e6,1);
   RNG next=randomBits;
   beam.scan(b,randomBits,l,r,true,1.e6,0);
   beam.scan(c,next,l,r,true,1.e6,2);
   assert(next.s==randomBits.s);
   for(auto s:{f,b,c}){
    assert(validOrder(s.p)&&s.cost<=B&&s.F()+1.e-12>=a.F());
    assert(abs(scoreF(s.p)-s.F())<1.e-12);
   }
   better+=c.F()>max(f.F(),b.F())+1e-10;
   both+=c.F()>a.F()+1.e-10;
   ++runs;
   if(trial%10==0){
    // Neither expired nor truncated searches may see old forward rows.
    f=a;b=a;
    beam.scan(f,randomBits,l,r,false,0.,1);
    assert(!beam.rows);
    beam.scan(b,randomBits,l,r,true,1.e6,2);
    assert(validOrder(b.p)&&b.F()+1.e-12>=a.F());
    ++partial;
   }
  }
 }
 assert(checks>1000&&better>0);
 printf("Beam pairs %d, joined search improved %d, exceeded both one-way passes %d. Expired first passes %d.\n",runs,both,better,partial);
 printf("Complement matches %ld, fully reconstructed and checked %ld, sampled hash collisions %ld.\n",events,checks,collisions);
}
