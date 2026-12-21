exec(open('interleave.py').read())
add(' void solve(State&s,double stop){',''' float rate[505][505]={},likely[505][505]={};
 void profile(){
  for(int t=0;t<n;t++){
   for(int i=0;i<N;i++){
    int a=p[t][i];if(i)++rate[p[t][i-1]][a];
    ++likely[i][a];
   }
  }
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   rate[i][j]=log1p(rate[i][j]*200./n);
   likely[i][j]=log1p(likely[i][j]*180./n);
  }
 }
''')
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc('views'))
rep('  int m=units;\n  Line*x=front', '''  int m=units;Heads*vx=queue0,*vy=queue1;reset(vx[0],m,rng,rev,l,r);
  Line*x=front''')
rep('    Mask choices=(heads|job[v].pref)&a;', '''    Mask group=vx[j].offered;
    Mask choices=(heads|job[v].pref)&a;
    if(source==1)choices=choices|group;
    else if(source==2)choices=heads|group;
    else if(source==3)choices=group;
    else if(source==4)choices=choices&(heads|group);
''')
rep('     if(fit<floor&&n>width/2&&h!=0)continue;', '''     fit+=direct*int(group.has(i))+structural*known[v][i]+slots*placement[at][i];
     if(fit<floor&&n>width/2&&h!=0)continue;''')
rep('t.hash=c.code;\n   }\n   swap(x,y);','''t.hash=c.code;
    advance(vy[j],vx[c.src],t.rem,i,m);
   }
   swap(x,y);swap(vx,vy);''')
rep('  static Band w;w.apply(st,rng,t+TL);', '''  FILE*archiveFile=fopen(getenv("BATCHFILE"),"rb");
  if(!archiveFile||fread(&net.n,sizeof(int),1,archiveFile)!=1||net.n<1||net.n>=net.M)return 4;
  if(fread(net.p,sizeof(net.p[0]),net.n,archiveFile)!=(unsigned)net.n)return 5;
  fclose(archiveFile);
  for(int i=net.n/12;i<net.n;i+=net.n/7){
   State p;p.init(vector<int>(net.p[i],net.p[i]+N));memory0.update(p);
  }
  net.profile();t=elapsed();
  static Band w;w.apply(st,rng,t+TL);''')
rep(' static Band w;double now=BEST_F;', ' static Band w;double now=BEST_F;') if False else None
rep('    w.apply(cur,rng,TL*.961);','    if(net.n)net.profile(),w.apply(cur,rng,TL*.961);')
rep('    static Band w;double now=BEST_F;', '    static Band w;double now=BEST_F;')
rep(' int width=level(20,200,382,675),degree=level(21,10,17,24)', ' int width=atoi(envs("WIDTH","375")),degree=atoi(envs("DEG","16"))')
