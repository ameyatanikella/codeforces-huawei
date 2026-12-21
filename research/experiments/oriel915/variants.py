from ideas import *
def archive(z):
 z=one(z,'static State BEST;', '''static int ideaFlags=0;static bool warming=false,collecting=false;
static double intervalBest=-1.e90;static int intervalP[505];
static void intervalOffer(const State&s,double x){
 if(x>intervalBest){intervalBest=x;copy_n(s.p.data(),N,intervalP);}
}
static State BEST;''')
 z=one(z,' double f=s.F();\n if(f>BEST_F)', ' double f=s.F();\n if(collecting)intervalOffer(s,f);\n if(f>BEST_F)')
 z=one(z,'static constexpr int M=3841,H=8192,K=12288,J=4096;', 'static constexpr int M=3841,H=8192,K=24576,J=4096;\n int maximum=0,hits=0,over=0,fullpasses=0,reverseWins=0,skipped=0,attempts=0;')
 z=one(z,'''  copy_n(s.p.data(),N,p[n++]);
  next+=(.985-start)/size;''','''  if(ideaFlags&2){
   if(intervalBest>-1.e80){copy_n(intervalP,N,p[n++]);intervalBest=-1.e90;}
   else skipped++;
  }else copy_n(s.p.data(),N,p[n++]);
  next+=(.985-start)/size;''')
 z=one(z,'void solve(State&s,double stop,int offset=0,double price=1.){','''void solve(State&s,double stop,int offset=0,double price=1.,bool rev=false){
  ++attempts;
  auto &in0=rev?O:PIN,&out0=rev?PIN:O;
  auto at=[&](int k){return rev?N-1-k:k;};''')
 z=one(z,'{uint32_t h=junction[a][b];return (h&524287)*slope-', '{uint32_t h=rev?junction[b][a]:junction[a][b];return (h&524287)*slope-')
 z=one(z,'int v=p[j+offset][k];','int v=p[j+offset][at(k)];')
 z=one(z,'int ref=s.p[k],prior=k?s.p[k-1]:N;', 'int ref=s.p[at(k)],prior=k?s.p[at(k-1)]:N;')
 z=one(z,'s.PO[k]*PIN[ref]*INV_B*price;', '(rev?s.PP[N]-s.PP[N-k]:s.PO[k])*in0[ref]*INV_B*price;')
 z=one(z,'||lo[z]>k||hi[z]<k)continue;', '||lo[z]>at(k)||hi[z]<at(k))continue;')
 z=z.replace('from.tokens*PIN[z]', 'from.tokens*in0[z]').replace('from.tokens+O[z]', 'from.tokens+out0[z]')
 z=one(z,'     if(q>=K)continue;', '''     if(q>=12288){++hits;if(!(ideaFlags&4))continue;}
     if(q>=K){++over;continue;}''')
 z=one(z,'int last=k+1<N?s.p[k+1]:N;', 'int last=k+1<N?s.p[at(k+1)]:N;')
 z=one(z,'   if(!q)break;\n   swap(u,v);','   maximum=max(maximum,q);fullpasses+=k==N-1;\n   if(!q)break;\n   swap(u,v);')
 z=one(z,'idx=a.prev;ans[k]=a.v;', 'idx=a.prev;ans[at(k)]=a.v;')
 z=one(z,'if(fullCost(ans)<=B)s.init(ans),offerBest(s);','if(fullCost(ans)<=B){s.init(ans);offerBest(s);reverseWins+=rev;}')
 z=one(z,'solve(s,stop,offset,price==1.?1.5:2.5);','solve(s,stop,offset,price==1.?1.5:2.5,rev);')
 z=one(z,'mirror(s,win,shortlist);chronicle.index();','mirror(s,win,shortlist);if(ideaFlags&1)tide.at+=5000;if(collecting)reverse(intervalP,intervalP+N);chronicle.index();')
 z=one(z,' if(soft&&frac>=reflect',' if(!warming&&soft&&frac>=reflect')
 z=one(z,' double nextMerge=.625;', ' bool reprice=true;double nextMerge=.625;')
 z=one(z,'if(!net.n&&frac>=net.next){','if(!warming&&reprice&&frac>=net.next){reprice=false;')
 z=one(z,'    net.save(s,frac);','''    if(!warming){
     if((ideaFlags&2)&&frac>=net.start){
      collecting=true;
      if(!win.total&&s.cost<=B)intervalOffer(s,s.F());
     }
     net.save(s,frac);
    }''')
 z=one(z,'   if(mainPass&&shortlist&&frac>=nextMerge', '   if(!warming&&mainPass&&shortlist&&frac>=nextMerge')
 z=one(z,'purse.reset();closeWindows();','collecting=false;purse.reset();closeWindows();')
 z=one(z,'    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));','''    if(net.n){
     double stop=min(TL*.945,tm+TL*0.05);
     net.solve(cur,stop);
     if((ideaFlags&8)&&elapsed()<stop)net.solve(cur,stop,0,1.,true);
    }''')
 z=one(z,'     net.solve(cur,min(TL*.992,elapsed()+TL*0.015),max(0,net.n-960));','''     double stop=min(TL*.992,elapsed()+TL*0.015);
     net.solve(cur,stop,max(0,net.n-960));
     if((ideaFlags&8)&&elapsed()<stop)net.solve(cur,stop,max(0,net.n-960),1.,true);''')
 return z
def warm(z):
 return one(z,'   anneal(cur,rng,TL*','''   if((ideaFlags&32)&&N>=50&&!BEST.p.empty()){
    vector<pair<double,int>> pool;
    for(int i=0;i<(int)seeds.size();++i){
     const auto&q=seeds[i].second;
     if(validOrder(q)&&fullCost(q)<=B)pool.push_back({-scoreF(q),i});
    }
    sort(pool.begin(),pool.end());
    vector<int> chosen;
    warming=true;
    for(auto [key,ix]:pool){
     State a;a.init(seeds[ix].second);bool good=true;
     for(int j:chosen){
      const auto&p=seeds[j].second;int same=0;
      for(int k=1;k<N;k++)same+=a.pos[p[k]]==a.pos[p[k-1]]+1;
      if(same>.72*N)good=false;
     }
     if(!good)continue;
     chosen.push_back(ix);
     State saved=BEST;double score=BEST_F;
     BEST=a;BEST_F=a.F();
     anneal(a,rng,elapsed()+TL*.025,.7);
     copy_n(BEST.p.data(),N,net.p[net.n++]);
     if(BEST_F<score)BEST=saved,BEST_F=score;
     memory0={};flow={};drift={};tide.at+=5000;
     if(chosen.size()>=3||elapsed()>TL*.23)break;
    }
    warming=false;cur=BEST;
    for(int i=0;i<N;i++)fill_n(dead[i],N,0);
   }
   anneal(cur,rng,TL*''')
def allideas():
 z=warm(archive(exactband(fastband(read('kagu')))))
 z=one(z,' N=(int)readInt();', ' N=(int)readInt();ideaFlags=atoi(envs("MODE","0"));')
 z=one(z,'   if((ideaFlags&32)&&N>=50', '''   if((ideaFlags&16)&&cutoff>.90)cutoff=.87;
   if((ideaFlags&128)&&cutoff>.90)cutoff=.94;
   if((ideaFlags&32)&&N>=50''')
 z=one(z,'    w.apply(cur,rng,TL*.98);','''    if(ideaFlags&16)w.width=352;
    w.apply(cur,rng,TL*((ideaFlags&64)?.95:.98));
    if(ideaFlags&64){
     cur=BEST;frontierSearch(cur,rng,9,1,1.,TL*.979);
     for(int h=0;h<2&&elapsed()<TL*.982;h++)frontierSearch(cur,rng,8,3,1.,TL*.988);
    }''')
 z=one(z,' string buf;',''' fprintf(stderr,"archive %d %d %d %d %d %d %d %d\\n",net.n,net.maximum,net.hits,net.over,net.attempts,net.fullpasses,net.reverseWins,net.skipped);
 string buf;''')
 return z
if __name__=='__main__':build('ideas',allideas())
