from gap2 import *
def cascade():
 z=w.replace('struct GapWalk {','''struct Cascade{
 int cfg=0,left=0,axis=0;
 int seen[16384];uint64_t signature[16384];
 double margin[505][505];
 int endpoint[505][16],inv[505][16],nrec=0,spot=0;
 void memory(const State&s){
  int t=spot;spot=(spot+1)&15;nrec=min(16,nrec+1);
  for(int k=0;k<N;k++){
   int u=s.p[k];
   endpoint[u][t]=s.at(k+1);inv[u][t]=s.at(k-1);
  }
 }''')
 z=z.replace('  steps++;','''  if(--left<0)return false;
  steps++;
  if((cfg&16)&&depth<D){
   uint64_t t=s.cost*0x9e3779b97f4a7c15ULL+s.Gi*0xbf58476d1ce4e5b9ULL+s.Ei*0xd6e8feb86659fd93ULL;
   int j=t>>50;
   if(seen[j]==stamp&&signature[j]==t)return false;
   seen[j]=stamp;signature[j]=t;
  }''')
 z=z.replace('  Move take;int moveGap=-1,pen=0;\n  double best=-hold,netroom=0;', '''  struct Pick{Move m;int next,pen;double room,score;};
  Pick group[6];int width=(cfg&1)?(depth==D?3:2):1;
  if(cfg&2)width=depth>=D-1?5:depth>D-4?2:1;
  if(cfg&4)width=depth==D?4:1;
  if(cfg&8)width=depth==D?1:2;
  int count=0;
  double best=-hold,probe=-1e5;''')
 z=z.replace('   double add=depth?min(.95,high*.96):0;', '''   int next=h==high?a:j1==high?c:a+dx;
   int x0=h==high?x:j1==high?y:z;
   int y0=h==high?B0:j1==high?C:A;
   double extra=(cfg&32)?.48*max(0.,h+j1+l-high-min({h,j1,l})-.065):0.;
   double correction=(cfg&64)?margin[x0][y0]:0.;
   double add=depth?min(.95,high*.96+extra+correction):0;''')
 z=z.replace('   int next=h==high?a:j1==high?c:a+dx;\n   double score=', '''   probe=max(probe,exact+add-room);
   double score=''')
 z=z.replace('   if(score>best){best=score;moveGap=next;pen=diff;take=m;netroom=exact;}','''   if(score<=best)return;
   for(int t=0;t<count;t++)if(group[t].m.a==a&&group[t].m.b==b&&group[t].m.c==c-1)return;
   int h0=min(width-1,count);
   while(h0&&group[h0-1].score<score)group[h0]=group[h0-1],--h0;
   group[h0]=Pick{m,next,diff,exact,score};count=min(count+1,width);
   if(count==width)best=group[count-1].score;''')
 z=z.replace('  for(int t=0;t<max(n,m);t++){','''  if((cfg&128)&&nrec>=2){
   int ix=r.range(nrec),l=0,h=0;
   for(int t=0;t<nrec;t++){
    ix++;if(ix==nrec)ix=0;
    int x=u<N?endpoint[u][ix]:-1,y=v<N?inv[v][ix]:-1;
    int i=y<0?-1:pos[y]+1,j=x<0?-1:pos[x];
    if(i>=0&&j>=0&&i!=g&&j!=g)test(g,i,j);
    auto offer=[&](int i,int j){
     int a=i-1,b=j+1;
     while(a>0&&endpoint[p[a-1]][ix]==p[a])a--;
     while(b<N&&endpoint[p[b-1]][ix]==p[b])b++;
     if(i<j||a>j)test(i,j,a);
     if(i<j||b<i)test(i,j,b);
    };
    if(j>=0&&j!=g&&u<N&&l<3)offer(g,j),l++;
    if(i>=0&&i!=g&&v<N&&h<3)offer(i,g),h++;
    if(l==3&&h==3)break;
   }
  }
  for(int t=0;t<max(n,m);t++){''')
 z=z.replace('     if(scheme&1)for(int q=0;q<min(m,5);q++){','''     if((cfg&256)&&j&&t<5){
      int d0=p[j-1];
      for(int q=0;q<min(nout[d0],4);q++){
       int k=pos[out[d0][q]];
       if((g<j)^(j<k)^(k<g))continue;
       test(g,j,k);
      }
     }
     if(scheme&1)for(int q=0;q<min(m,5);q++){''')
 z=z.replace('    if(i!=g&&i!=g+1)for(int z=1;z<=d;z++){','''    if((cfg&256)&&i<N&&t<5){
     int u0=p[i];
     for(int q=0;q<min(nin[u0],4);q++){
      int k=pos[in[u0][q]]+1;
      if((i<g)^(g<k)^(k<i))continue;
      test(i,g,k);
     }
    }
    if(i!=g&&i!=g+1)for(int z=1;z<=d;z++){''')
 z=z[:z.index('  if(moveGap<0)')]+'''  if(cfg&64){
   double err=clamp(probe-loss[u][v],-.34,.25);
   margin[u][v]+=.14*(err-margin[u][v]);
  }
  for(int i=0;i<count;i++){
   auto q=group[i];
   Move take=q.m;
   if(q.room<=1e-10&&(!depth||left<=0||(i&&q.score<group[0].score-.26)))break;
   turn(s,w,take,q.pen);
   if(q.room>1e-10||chain(s,w,r,q.next,depth-1,q.room))return true;
   take.b=take.a+take.c+1-take.b;take.dGi=-take.dGi;take.dEi=-take.dEi;take.dC=-take.dC;
   turn(s,w,take,-q.pen);
  }
  tag[u][v]=0;
  return false;
 }
'''+z[z.index(' void run(State&s'):]
 z=z.replace('  scheme=atoi(envs("MODE","1"));','''  cfg=atoi(envs("MODE","1"));scheme=17;
  if(cfg&512)scheme|=2;
  if(cfg&1024)scheme|=4;
  if(cfg&2048)scheme|=8;
  if(cfg&4096)scheme|=64;
  if(cfg&8192)scheme&=~16;''')
 z=z.replace('  D=16;','  D=cfg&16384?8:16;')
 z=z.replace('    ++stamp;tot++;','''    ++stamp;tot++;
    left=cfg&32768?96:cfg&65536?12:32;
    if((cfg&128)&&!(stamp&127))memory(s);''')
 return z
if __name__=='__main__':(b/'cascade.cpp').write_text(probe(s,cascade(),'static Cascade z;z.run(cur,rng,elapsed()+TL);'))
