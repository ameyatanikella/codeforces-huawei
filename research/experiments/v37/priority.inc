// A power law over the ranks of weak outgoing links. Build one set of
// inverse CDF indices per problem size, then refresh their identities.
struct Focus {
 double tau=atof(envs("POWER37",".93")),start=atof(envs("ACT37","0"));
 int travel=atoi(envs("LIFT37","0")),kind=atoi(envs("DIR37","1"));
 int scale=atoi(envs("JUMP37","0")),size=0,slot[4096];
 int anchor=-1,next=-1,sign=1;
 void weights(int m){
  size=m;
  double acc[505],d=0;
  for(int i=0;i<m;i++)acc[i]=d+=pow(i+1.,-tau);
  int r=0;
  for(int i=0;i<4096;i++){
   while(r+1<m&&acc[r]*4096<d*(i+.5))++r;
   slot[i]=r;
  }
 }
 void list(pair<double,int>*key,int m){
  if(size!=m)weights(m);
  sort(key,key+m);
  BADN=4096;
  for(int i=0;i<BADN;i++)BADA[i]=key[slot[i]].second;
 }
 int choose(const State&s,uint64_t b){
  int u=BADA[((b>>16&65535)*BADN)>>16];
  if(!travel)return u;
  if(anchor<0||int((b>>2)&7)>=travel)sign=(b&32)?1:-1;
  else{
   int pos=s.pos[anchor];
   bool changed=s.at(pos+1)!=next;
   if(kind==0)sign=b&32?1:-1;
   else if(kind==1?!changed:kind==2?changed:false)sign=-sign;
   int step=1+int((b>>6)&scale);
   int x=pos+sign*step;
   if(x<0||x>=N-1){sign=-sign;x=pos+sign*step;}
   if(x>=0&&x<N-1)u=s.p[x];
  }
  anchor=u;next=s.at(s.pos[u]+1);
  return u;
 }
} focus;
