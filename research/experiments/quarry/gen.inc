struct Film{
 int mode=atoi(envs("FILM","0"));
 double begin=atof(envs("BEGIN","0.283")),quality=-1e90;
 double penalty=atof(envs("PEN","1.2"));
 int offset=0;long steps=0;int legal=0;
 double dp=0,band=0;
 // Correct a missed deadline by shifting a legal predecessor, or fix
 // an early job by letting a later job advance.
 void fix(short *p,bool rev){
  for(int h=0;h<N;h++){
   int k=rev?N-1-h:h,v=p[k];
   if(rev?k<=hi[v]:k>=lo[v])continue;
   int d=rev?-1:1,l=k;
   for(int j=k+d;unsigned(j)<unsigned(N)&&abs(k-j)<=16;j+=d){
    int z=p[j];
    if(rev?k>hi[z]:k<lo[z])continue;
    bool ok=true;
    for(int t=k;t!=j;t+=d){
     int x=p[t];
     if((rev?isAnc(x,z):isAnc(z,x))||(rev?t<=lo[x]:t>=hi[x])){ok=false;break;}
    }
    if(ok){l=j;break;}
   }
   if(l==k)continue;
   int x=p[l];for(int t=l;t!=k;t-=d)p[t]=p[t-d];p[k]=x;
  }
 }
 void sample(const State&s,const WindowPenalty&w,double f,long it){
  steps=it;
  if(f<begin||net.n>=net.size)return;
  if(!net.n&&!offset){net.start=begin;net.next=begin;}
  if(mode==1){
   bool head=f>=net.next;
   if(head){net.save(s,f);quality=-1e90;offset=1;}
   double score=s.F()-scal*penalty*w.total*.25;
   if(score>quality){if(!head)copy_n(s.p.data(),N,net.p[net.n-1]);quality=score;}
   return;
  }
  if(f<net.next)return;
  net.save(s,f);offset=1;
  if(mode==2&&w.total){
   auto p=net.p[net.n-1];bool rev=net.n&1;fix(p,rev);fix(p,!rev);
  }
 }
 void print(){
  for(int i=0;i<net.n;i++){
   bool ok=true;
   for(int j=0;j<N;j++){int v=net.p[i][j];if(j<lo[v]||j>hi[v]){ok=false;break;}}
   legal+=ok;
  }
  fprintf(stderr,"trace %.8f %.8f %.2f %d %.4f\n",dp,band,100.*legal/max(1,net.n),net.n,steps*1e-6);
 }
} film;
