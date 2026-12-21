// One common remaining set, a prefix and a suffix. The next slot is
// filled from a prescribed side. Both exposed endpoints stay live.
struct Two{
 Mask rem,due,release;
 int l,r,a,b;unsigned hash;
 double value;
};
struct Pick{double value,fit;unsigned key;short parent,item;};
Two sides[2][W];Pick picks[W*(K+M/2+3)];
Mask post[M],reverseList[M];
int early[M],pre[M],lb[M][M],ub[M][M];
int batch=atoi(envs("BATCH","4")),policy=atoi(envs("ORDER","0")),both=atoi(envs("BOTH","0"));
double anchor=atof(envs("DELAY","0")),bonus=atof(envs("RUNBON","0"));
void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){
 prepare(s,rng,l,r,rev);
 int m=units,limit=r-l;
 for(int i=0;i<=m;i++){
  post[i]={};
  int a=0,b=N;
  for(int j=i;j<m;j++){
   lb[i][j]=a=max(a,job[j].early-pi[j]+pi[i]);
   ub[i][j]=b=min(b,job[j].late-pi[j]+pi[i]);
  }
  early[i]=i;
  double rank[K];int nn=0,ind[K],k=i?i-1:m;
  for(int j=0;j<m;j++)if(i!=j&&j!=k){
   double z=value[j][i]-disp*(.014*abs(pi[i]-pi[j+1])+.2*min(4,max({0,job[j].early+job[j].len-pi[i],pi[i]-job[j].late-job[j].len})));
   if(nn==degree&&rank[nn-1]>=z)continue;
   int t=min(nn,degree-1);
   while(t&&rank[t-1]<z)rank[t]=rank[t-1],ind[t]=ind[t-1],--t;
   rank[t]=z;ind[t]=j;nn=min(nn+1,degree);
  }
  reverseList[i]={};
  for(int j=0;j<nn;j++)reverseList[i].mark(ind[j]);
 }
 for(int i=0;i<m;i++)for(Mask d=job[i].pred;d;)post[d.pop()].mark(i);
 sort(early,early+m,[&](int i,int j){return job[i].early+job[i].len>job[j].early+job[j].len;});
 for(int i=0;i<m;i++)pre[early[i]]=i;
 Two*x=sides[0],*y=sides[1];
 x[0]={prefix(m),prefix(m),prefix(m),m,m,0,limit,0,0.};
 int n=1,best=-1,index=0,id=0,u0=0,u1=0;
 double high=1.e-11,low=-1.,ev=fee*(.45+1.1*rng.uni()),eta=noise*1.7*rng.uni(),inv=INV_B/unit;
 bool way[M]={};
 int late=int(m*anchor),burst=batch>0?batch:1+rng.range(16);
 bool right=false;int left=late+burst;
 auto top=[](Mask b){return b.b?127-__builtin_clzll(b.b):63-__builtin_clzll(b.a);};
 for(int k=0;k<m&&n;k++){
  if(!(k&3)&&elapsed()>stop)break;
  if(--left<0){
   right=policy==1?rng.range(2):!right;
   left=policy==2?rng.range(2*burst):burst-1;
  }
  way[k]=right;
  int num=0;generation++;int counts[256]={};double floor=low-margin;
  for(int j=0;j<n;j++){
   Two&t=x[j];Mask a=t.rem;
   int w=right?early[t.release.first()]:dueOrder[t.due.first()];
   int clearance=right?t.b-job[w].early-job[w].len:job[w].late-t.a;
   if(clearance<0)continue;
   Mask heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};
   Mask tails={a.a&~((a.a>>1)|(a.b<<63)),a.b&~(a.b>>1)};
   Mask choices=right?tails|(reverseList[t.r]&a):heads|(job[t.l].pref&a);
   int gaps=heads.count();
   if(both)choices=choices|heads|tails;
   int base=right?top(tails):heads.first();
   int second=base+(right?-1:1);
   if(second>=0&&second<m&&a.has(second))choices.mark(second);
   if(!clearance)choices={},choices.mark(w);
   while(choices){
    int i=choices.pop();auto&z=job[i];
    int pos=right?t.b-z.len:t.a;
    if(pos<z.early||pos>z.late||(i!=w&&clearance<z.len)||((right?post[i]:z.pred)&a))continue;
    int g=gaps+int(i&&a.has(i-1))+int(a.has(i+1))-1;
    if(g>cap)continue;
    checked++;
    ll C=0;
    if(i!=base){
     Mask prior=prefix(i+right);
     if(right)prior={~prior.a,~prior.b};
     for(Mask b=a&prior;b;){
      int u=b.first(),e;
      if(u<64){
       U64 bits=(~b.a)&(~0ULL<<u);
       if(bits){e=__builtin_ctzll(bits);b.a&=~0ULL<<e;}else{e=64;b.a=0;}
      }else{U64 bits=(~b.b)&(~0ULL<<(u-64));e=64+__builtin_ctzll(bits);b.b&=~0ULL<<(e-64);}
      C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;
     }
     if(right)C=-C;
    }
    int X=right?t.l:i,Y=right?i:t.r;
    double d=t.value+(right?value[i][t.r]:value[t.l][i])-C*inv;
    int at=t.a+(right?0:z.len);
    if(g<2){
     int u=0,e=0;double score;
     if(g){
      Mask b=a;b.del(i);u=b.first();e=u+m-k-1;
      score=(at>=lb[u][e-1]&&at<=ub[u][e-1])?d+value[X][u]+value[e-1][Y]:-1.;
     }else score=d+value[X][Y];
     joined++;
     if(score>high)best=k,high=score,index=j,id=i,u0=u,u1=e;
     if(!g)continue;
    }
    double fit=d-ev*g+eta*shock[rng.next()&4095]+bonus*(i==base);
    if(fit<floor&&n>width/2)continue;
    unsigned code=(t.hash^key[i])+key[X]*1551u+key[Y]*21277u+unsigned(at)*3812015803u;
    int hash=code>>16,e;
    if(tab[hash]==generation&&picks[loc[hash]].key==code){
     e=loc[hash];if(d<=picks[e].value)continue;
     counts[cutbin[e]]--;
    }else tab[hash]=generation,loc[hash]=e=num++;
    int bin=clamp(84+int((fit-low)*bins),0,255);
    counts[bin]++;cutbin[e]=bin;
    picks[e]={d,fit,code,short(j),short(i)};
   }
  }
  visits+=n;
  int size=width,minbin=255;
  while(minbin>0&&size>counts[minbin])size-=counts[minbin--];
  if(num>=width)low+=(minbin-84)/bins;else low=max(-3.,low-.2);
  n=0;
  for(int a=0;a<num&&n<width;a++){
   int b=cutbin[a];if(b<minbin||(b==minbin&&--size<0))continue;
   int j=n++;auto&c=picks[a];int i=c.item;auto&z=job[i];auto&t=y[j];t=x[c.parent];t.value=c.value;
   route[k][j]={c.parent,c.item};t.rem.del(i);t.due.del(z.deadline);t.release.del(pre[i]);t.hash^=key[i];
   if(right)t.r=i,t.b-=z.len;else t.l=i,t.a+=z.len;
  }
  swap(x,y);
 }
 calls++;
 if(best<0)return;
 int ids[M],chosen[M],a=0,b=m;
 chosen[best]=id;
 for(int k=best-1;k>=0;k--){auto h=route[k][index];chosen[k]=h.job;index=h.father;}
 for(int k=0;k<=best;k++)if(way[k])ids[--b]=chosen[k];else ids[a++]=chosen[k];
 for(int i=u0;i<u1;i++)ids[a++]=i;
 if(a!=b)abort();
 auto p=s.p;
 int pos=l;
 for(int k=0;k<m;k++){
  auto&z=job[ids[rev?m-1-k:k]];
  for(int j=z.at;j<z.to;j++)p[pos++]=s.p[j];
 }
 if(!validOrder(p))abort();
 if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s),won++;
}
