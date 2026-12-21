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
insert(' const bool adapt=N>=20', ''' const int mode=atoi(envs("MODE","0")),width=atoi(envs("WIDTH","4")),bias=atoi(envs("BIAS","6"));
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
insert('static bool propose(','''struct Alternatives {
 int key[505][8],sz[505]={};
 void add(int u,int v){
  if(u<0||v<0)return;
  int *q=key[u],n=min(sz[u],8);
  for(int k=0;k<n;++k)if(q[k]==v)return;
  q[sz[u]++&7]=v;
 }
 int get(int u,RNG&rng){
  int n=min(sz[u],8);
  return n?key[u][rng.range(n)]:-1;
 }
};
static Alternatives memory,past;
static int hist,ph,alt,rangeh;
static void remember(const State&s,Move&m){
 auto link=[&](int i){int x=s.at(i-1),y=s.at(i);memory.add(x,y);past.add(y,x);};
 link(m.a);link(m.c+1);
 if(m.type==0)link(m.b);
 if(m.type==1){link(m.a+1);link(m.c);}
 if(m.type==2){link(m.j);link(m.b);}
}''')
rep('if(shortlist&&recent.count>=4&&(r1>>32)<1073741824u){','''if(shortlist && int((r1>>32)&31)<hist){
   bool rev=ph && (r1&1);
   int v=rev?past.get(px,rng):memory.get(px,rng);
   if(v<0)return false;
   y=s.pos[v];if(rev)swap(x,y);
  }
  else if(shortlist&&recent.count>=4&&(r1>>32)<1073741824u){''')
rep('coalBwd[px]', 'coalBwd[s.p[x]]')
rep('  Move m;\n  if(shortlist &&','  Move m;\n  if(shortlist &&')
rep('   applyMove(s,m);\n   win.update','   if(hist)remember(s,m);\n   applyMove(s,m);\n   win.update')
rep('   applyMove(s,m);\n  }\n  if(m.type==2)','   if(hist)remember(s,m);\n   applyMove(s,m);\n  }\n  if(m.type==2)')
insert(' const int mode=atoi', ''' hist=atoi(envs("HIST","8"));ph=atoi(envs("PH","1"));alt=atoi(envs("ALT","0"));rangeh=atoi(envs("RANGE","0"));''')
rep('if(hist)remember(s,m);\n   applyMove(s,m);\n   win.update','if(hist&&(!alt||win.total==0))remember(s,m);\n   applyMove(s,m);\n   win.update')
rep('if(soft){\n   int old=win.before(m);','''if(rangeh&&d*invT> -rangeh&&d<0){
   auto add=[&](int i,int j){int u=s.at(i-1),v=s.at(j);memory.add(u,v);past.add(v,u);};
   if(m.type==0){add(m.a,m.b);add(m.b,m.c+1);add(m.c+1,m.a);}
  }
  if(soft){
   int old=win.before(m);''')
Path('lab.cpp').write_text(s)
