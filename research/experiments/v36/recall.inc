// Multiscale online samples of the walk, one outgoing request at a time.
struct Journal{
 int kind=atoi(envs("JOURNAL","1")),pace=atoi(envs("PACE","8192")),dec=atoi(envs("DEC","2"));
 int use=atoi(envs("SUB","6")),refill=atoi(envs("REFILL","1")),pl=atoi(envs("PEAK","0"));
 int step=0,filled=0,index[505]={},prev[505]={};
 int book[505][16];
 ll changed=0,placed=0,asked=0,read=0,skipped=0;
 void push(const State&s){
  ++step;
  if(!filled){
   for(int k=0;k<N;k++){
    int u=s.p[k];prev[u]=s.at(k+1);
    fill_n(book[u],16,prev[u]);
   }
   ++filled;
   return;
  }
  int slot=step&15;
  if(kind==1){
   int p=31-__builtin_clz(unsigned(dec));
   int j=(step>>p)+1;
   slot=min(16-dec,(int)__builtin_ctz(unsigned(j))*dec)+(step&(dec-1));
  }
  for(int k=0;k<N;k++){
   int a=s.p[k],b=s.at(k+1);
   int q=slot;
   if(prev[a]!=b)changed++;
   else if(kind==2||kind==3)continue;
   prev[a]=b;
   if(kind==2)q=index[a]++&15;
   if(kind==3){
    int i=0;while(i<15&&book[a][i]!=b)i++;
    while(i){book[a][i]=book[a][i-1];--i;}
    q=0;
   }
   book[a][q]=b;placed++;
  }
 }
 int pick(const State&s,int u,int raw,unsigned rb){
  ++asked;
  int v=raw;
  if(int(rb>>5&7)<use&&filled){
   int w=kind==3?(rb&256?rb&3:rb&15):rb&15;
   v=book[u][w];++read;
  }
  if(refill&&(v<0||s.pos[v]==s.pos[u]+1)){
   ++skipped;
   return -2;
  }
  return v;
 }
} journal;
