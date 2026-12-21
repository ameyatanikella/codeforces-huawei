 int16_t raw[M][505];
 int length=atoi(envs("PART","74")),sizes=atoi(envs("SIZES","1250")),rounds=atoi(envs("ROUNDS","10000")),align=atoi(envs("ALIGN","1")),spread=atoi(envs("SPREAD","0"));
 double keep=atof(envs("KEEP","0")),where=atof(envs("BORN","0"));
 ll stage=0,changed=0;
 void project(State&s,RNG&rng,double stop){
  int a=n;
  for(int i=0;i<n;i++)copy_n(p[i],N,raw[i]);
  int card[M],place[505],count[505];
  int i0=int(where*a);
  for(int j=0;j<a;j++)card[j]=j;
  for(int t=0;t<rounds&&elapsed()<stop;t++){
   n=min(sizes,a-i0);
   if(n<a-i0)for(int k=i0;k<n+i0;k++)swap(card[k],card[k+rng.range(a-k)]);
   int first=0,mid=0,lo1=0,u0=0;
   for(int h=0;h<n;h++){
    auto q=raw[card[h+i0]];
    if(!length||rng.uni()<keep){copy_n(q,N,p[h]);continue;}
    if(!h||align==1||(align>1&&h%align==0)){
     int run=spread==0?length:spread==1?length/2+rng.range(length+1):max(5,int(length*pow(2,rng.uni()*3.6-1.8)));
     first=1+rng.range(run);mid=run;
     if(!h)lo1=first,u0=mid;
     if(align<0){first=lo1;mid=u0;}
     int last=first,start=0;
     for(int i=0;i<N;i++){
      if(i==last){start=i;last=i+mid;}
      place[s.p[i]]=start;
     }
    }
    for(int i=0;i<N;i++)count[i]=i;
    for(int i=0;i<N;i++){int v=q[i];p[h][count[place[v]]++]=v;}
   }
   double f=s.F();solve(s,stop);stage++;if(s.F()>f)changed++;
  }
 }
