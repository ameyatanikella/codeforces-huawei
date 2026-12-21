int main(){
 T_START=chrono::steady_clock::now();
 long long all=0,picks=0,disagree=0,trials=0;
 for(int rep=0;rep<108;rep++){
  int n=rep==0?500:rep%3==0?8:4+randomBits.range(5);State a=generateCase(n,rep,false);
  double q=1./QG_EST,scale=29000/(q*100+.002);
  pricing.alpha=(int(randomBits.range(36))-10)*.05;
  pricing.tilt=(int(randomBits.range(24))-12)*.04;
  pricing.set(a,q,scale);
  int sum[4]={};
  for(int i=0;i<n;i++){
   sum[1]+=pricing.row[i]+pricing.column[i];
   sum[2]+=pricing.row[i];sum[3]+=pricing.column[i];
  }
  vector<int> p=a.p;
  do{
   int score[4]={};
   int prev=n;
   for(int k=0;k<=n;k++){
    int v=k==n?n:p[k];
    for(int b=0;b<4;b++)score[b]+=pricing.bank[b][prev][v];
    prev=v;
   }
   for(int b=1;b<4;b++)assert(score[b]+sum[b]==score[0]);
   ++all;
   if(n>8)break;
  }while(next_permutation(p.begin(),p.end()));
  for(int m=0;m<3000;m++){
   int i=1+randomBits.range(n-1),j=1+randomBits.range(n-1);
   merit=pricing.bank[0];int t=crossVal(a,i,j);
   for(int b=1;b<4;b++){
    merit=pricing.bank[b];assert(crossVal(a,i,j)==t);picks++;
   }
   int x=randomBits.range(n),y=randomBits.range(n),old=0,newp=0;
   for(int k=1;k<=2;k++){
    int r=(x+k)%n,d=(y+k)%n;
    if(pricing.bank[0][r][d]<pricing.bank[0][(x+old)%n][(y+old)%n])old=k;
    if(pricing.bank[1][r][d]<pricing.bank[1][(x+newp)%n][(y+newp)%n])newp=k;
   }
   disagree+=old!=newp;trials++;
  }
 }
 printf("Verified %lld complete paths and %lld crossed pairs. Partial rankings changed %lld of %lld times.\n",all,picks,disagree,trials);
}
