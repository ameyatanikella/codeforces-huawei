from pathlib import Path
import sys
s=Path('base.cpp').read_text()
def rep(src,tgt):
 global s
 assert s.count(src)==1,(src,s.count(src))
 s=s.replace(src,tgt)
def replace_section(start,end,content=''):
 global s
 i=s.index(start);j=s.index(end,i)
 s=s[:i]+content+s[j:]
def insert(start,content):
 rep(start,content+'\n'+start)
rep('int type=0,a=0,b=0,c=0,dGi=0,dEi=0;','int type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;')
insert('static inline bool feasibleMove(',Path('four.inc').read_text())
rep('return m.type==0?feasibleBlock(s,m):feasibleSwap(s,m);','return m.type==2?fourFeas(s,m):m.type==0?feasibleBlock(s,m):feasibleSwap(s,m);')
rep('if(m.type==0)applyBlock(s,m);','if(m.type==2)fourApply(s,m);else if(m.type==0)applyBlock(s,m);')
rep('if(m.type){\n   int x=s.p[a],y=s.p[c]', '''if(m.type==2){
   int j=m.j,d=c+1,z=-old;
   if(!run(a,b-1,d-b,z,reject)||!run(j,c,a-j,z,reject)||!run(b,j-1,d-j-b+a,z,reject))return forbidden;
   return z;
  }
  if(m.type){
   int x=s.p[a],y=s.p[c]''')
rep('if(m.type){\n   refresh(s,a);','if(m.type==1){\n   refresh(s,a);')
rep('m.type?precedenceSwap(s,m):precedenceBlock(s,m)','m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):precedenceBlock(s,m)')
insert(' const bool adapt=N>=20', ''' const int mode=atoi(envs("MODE","2")),width=atoi(envs("WIDTH","4")),bias=atoi(envs("BIAS","6"));
 const double factor=atof(envs("FACTOR","1")),initprice=atof(envs("EXTRA","1"));
 long n4=0;''')
rep('double target=(shortlist?', 'double target=factor*(shortlist?')
rep('price=1.0+extra*','price=1.0+initprice*extra*')
rep('if(!propose(s,rng,m,shortlist))continue;', '''if(shortlist && (rng.s>>60)<(unsigned)mode){
   if(!four(s,rng,m,width,bias))continue;
  }else if(!propose(s,rng,m,shortlist))continue;''')
rep('  accepted++;','''  if(m.type==2)++n4;
  accepted++;''')
rep(' BADN=0;\n}', ''' if(getenv("LOG"))fprintf(stderr," it%ld a%ld n4%ld adj%.3f ",iters,accepted,n4,adj);
 BADN=0;
}''')
insert('static void anneal(',Path('quick.inc').read_text())
insert(' bool soft=mainPass&&shortlist',''' const int fq=atoi(envs("FQ","11"));extended=atoi(envs("EXT","1"));
 if(shortlist)initQ(shortlist);''')
rep('rerank(s,(u+1)%N);','rerank(s,(u+1)%N);fillQ(u,shortlist);fillQ((u+1)%N,shortlist);')
rep('}else if(!propose(s,rng,m,shortlist))continue;','''}else if(shortlist && int((rng.s>>60))<mode+fq){
   if(!quick(s,rng,m))continue;
  }else if(!propose(s,rng,m,shortlist))continue;''')
insert('static void makeCandidates()',Path('prices.inc').read_text())
rep(' makeCandidates();',' edgePrices(1.0/QG_EST);\n makeCandidates();')
rep('return wEdge(a,x)>wEdge(a,y);','return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];')
rep('double value=join-0.52*lost-min(penV,penU)-scale*(0.25*abs(i-j)/N);','''double forgone=p<0?0:lost-res[p];
  double value=join-gammaX*forgone-(1-gammaX)*bid[v]*alpha-min(penV,penU)-scale*(0.25*abs(i-j)/N);''')
rep('if(v==preferred[u].front())value+=1.2*scale;','if(v==preferred[u].front())value+=.35*scale;')
rep('v-max(v,BESTV[a])','v-max(v,BESTV[a])-gammaX*bid[b]')
rep('sv(a,c)*s.invQG-0.002*rv(a,c)','sv(a,c)*s.invQG-0.002*rv(a,c)-gammaX*bid[c]')
insert(' const int mode=atoi',''' const int local=atoi(envs("LOCAL","0")),burst=atoi(envs("BURST","0"));
 if(heat>.5)edgePrices(1.0/max(1.0,Qsum+s.G));''')
rep('if((iters&511)==0){','''if(mainPass&&iters&&(iters&2097151)==0&&burst)edgePrices(s.invQG);
    if((iters&511)==0){''')
rep('if(shortlist && (rng.s>>60)<(unsigned)mode){','''if(local && shortlist && ((rng.s>>50)&15)<(unsigned)local){
   int a=rng.range(N-1),w=min(N-a-1,4+rng.range(46));
   m.a=a;m.c=a+1+rng.range(w);m.b=(rng.next()&1)?a+1+rng.range(min(6,m.c-a)):m.c-rng.range(min(6,m.c-a));
   deltaBlock(s,m);
  }else if(shortlist && (rng.s>>60)<(unsigned)mode){''')
insert(' const int mode=atoi','''const double cooldown=atof(envs("COOL","1")),stopsoft=atof(envs("SOFT",".85")),CH=atof(envs("CH","1"));const int sched=atoi(envs("SCHED","0"));''')
rep('double u=frac/0.85;','double u=frac/stopsoft;')
rep('pow(decay,frac);','pow(decay,frac*cooldown);')
rep('if(iters&&!win.total)++feasibleSamples;', 'if(iters&&!win.total)++feasibleSamples;')
rep('control=clamp(control*exp(.10*(.18-feasibleSamples/32.0)),.10,3.0);','control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),.04,4.0);')
rep('double frac=(t-start)*invDur;', '''double frac=(t-start)*invDur;
   if(mainPass){
    if(sched==1)frac=sqrt(frac);
    if(sched==2)frac=frac*(1.5-.5*frac);
    if(sched==3)frac=frac*(.6+.4*frac);
   }''')
insert('static void anneal(','''static State bank[32];static int records=0;''')
rep('recent.save(peak);','''recent.save(peak);
      if((iters&524287)==0)bank[records++%32]=peak;''')
insert('int main(){',Path('stitch.inc').read_text()+Path('weave.inc').read_text())
rep('anneal(cur,rng,TL*0.865,0.7);','''double cut=atof(envs("CUT",".88"));
   anneal(cur,rng,TL*cut,0.7);
   double startG=BEST_F;int tried=0;
   int cross=atoi(envs("CROSS","1"));
   if(cross&&!BEST.p.empty()&&N>=50){
    int R=min(32,records);
    for(int i=0;i<R&&elapsed()<TL*.919;++i){
     State z=BEST;
     weave(z,bank[(records-1-i)%32],TL*.919);tried++;
    }
   }
   if(getenv("LOG"))fprintf(stderr," merge%.7f/%d ",BEST_F-startG,tried);
   if(N>=30)stitchSearch(rng,TL*.954);''')
rep('exchangeSearch(cur,rng,TL*0.90,lagMu);','if(N<30)exchangeSearch(cur,rng,TL*0.90,lagMu);')
rep('anneal(b2,rng,TL*0.922,0.28,lagMu);','if(N<30)anneal(b2,rng,TL*0.922,0.28,lagMu);')
rep('TL*0.945,lagMu','TL*0.967,lagMu')
s=s.replace('envs("SOFT",".85")','envs("SOFT",".96")').replace('envs("EXTRA","1")','envs("EXTRA",".45")').replace('envs("CH","1")','envs("CH",".15")')
Path('lab.cpp').write_text(s)
