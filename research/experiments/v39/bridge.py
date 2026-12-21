"""Meet complementary labels in a bidirectional beam."""
def apply(rep,d,opt):
    dynamic='EXP' in opt
    def value(k,v):
        if dynamic:return 'atoi(envs("G_'+k.upper()+'","'+str(v)+'"))'
        return str(opt.get(k,v))
    rep(' int width=244,degree=15,span=112,cap=6;',f''' int width={value("width",244)},degree=15,span={value("span",112)},cap=6;
 int both={value("both",1)};
 // A label has a score for all links and all token pairs inside one
 // half, excluding constants internal to each piece. Forward totals
 // count output tokens. Backward totals count input prices.
 struct Half{{double score;ll sum;unsigned code;short next,father,job;}};
 Half memory[M][W],side[2][W];
 int rows=0;short start[M][2048];''')
    rep(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop,int join=0){')
    rep('  int m=units;\n  Line*x=', '''  int m=units;
  int split=-1,first=0,last=0;
  if(join==1)rows=0;
  unsigned full=0;
  double baseCost=0;
  if(join==2){
   for(int i=0;i<m;i++){
    full^=key[i];
    baseCost+=prior[i]-po[i]*job[i].p*INV_B;
   }
   baseCost+=prior[m];
  }
  side[0][0]={};
  Line*x=''')
    rep('   int cap=width,minbin=255;', '''   if(join==1)rows=k+1,memset(start[k],-1,sizeof start[k]);
   int cap=width,minbin=255;''')
    rep('   swap(x,y);\n  }\n\n  if(best>=0){','''   if(join){
    // The reverse label contains k+1 pieces. A complementary forward label has
    // m-k-1. Hash matches are filters only, checked again on replay.
    int h=m-k-2;
    for(int j=0;j<n;j++){
     auto e=route[k][j];
     auto &u=side[k&1][e.father];
     auto &v=side[1-(k&1)][j];
     auto &z=job[e.job];
     int a=x[e.father].last;
     v.score=u.score+(rev?w(z.from,job[a].last):w(job[a].last,z.from))-u.sum*z.p*INV_B;
     v.sum=u.sum+z.o;
     v.code=u.code^key[rev?m-1-e.job:e.job];
     if(join==1){
      auto &head=start[k][v.code&2047];
      v.next=head;v.job=e.job;v.father=e.father;
      memory[k][j]=v;head=j;
     }else if(h>=0&&h<rows){
      unsigned want=full^v.code;
      for(int b=start[h][want&2047];b>=0;b=memory[h][b].next){
       auto &q=memory[h][b];
       if(q.code!=want)continue;
       // Each left output is billed once at every right input.
       double total=q.score+v.score+w(job[m-1-q.job].from,z.last)-q.sum*v.sum*INV_B;
       if(total>baseCost+high*unit+1e-12){
        high=(total-baseCost)/unit;split=h;first=b;last=j;
       }
      }
     }
    }
   }
   swap(x,y);
  }

  if(split>=0){
   // Reconstruct piece IDs before writing variable-length pieces.
   // Reject collisions, then check the true nonlinear objective.
   Mask used{};
   int ids[M];
   for(int k=split;k>=0;k--){
    auto &e=memory[k][first];ids[k]=m-1-e.job;first=e.father;
   }
   for(int k=m-split-2;k>=0;k--){
    auto e=route[k][last];ids[m-k-1]=e.job;last=e.father;
   }
   auto p=s.p;int at=l;
   for(int i=0;i<m;i++){
    int j=ids[i];if(used.has(j))return;
    used.mark(j);
    auto &z=job[j];
    for(int a=z.at;a<z.to;a++)p[at++]=s.p[a];
   }
   if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F()+1e-12)s.init(p),offerBest(s);
   return;
  }
  if(best>=0){''')
    rep('      if(cost>high)high=cost,best=k,owner=j,id0=i;', '      if(cost>high)high=cost,best=k,owner=j,id0=i,split=-1;')
    rep('   scan(s,rng,l,l+a,rng.range(2),stop);','''   if(!both)scan(s,rng,l,l+a,rng.range(2),stop);
   else{
    double f=s.F();
    scan(s,rng,l,r,false,stop,1);
    if(s.F()==f&&elapsed()<stop)scan(s,rng,l,r,true,stop,2);
   }''')
    if dynamic:
        rep('  if(split>=0){', '''  if(split>=0){
   fprintf(stderr,"cross %d %d %.10g\\n",m,split,high*unit);''')
    if 'tail' in opt:
        rep('    static Band w;','')
        rep('  {\n   double cutoff=.82;', '  static Band w;\n  {\n   double cutoff=.82;')
        rep('   polish(s,TL);', '''   polish(s,TL);
   // Use spare time after polish converges, keeping every legal gain.
   if(N>=50&&elapsed()<TL-.001){
    s=BEST;
    w.apply(s,rng,TL);
   }''')
