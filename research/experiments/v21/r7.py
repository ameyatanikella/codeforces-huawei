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
insert('static void anneal(',Path('quick.inc').read_text())
insert(' bool soft=mainPass&&shortlist',''' const int fq=atoi(envs("FQ","12"));extended=atoi(envs("EXT","0"));
 if(shortlist)initQ(shortlist);''')
rep('rerank(s,(u+1)%N);','rerank(s,(u+1)%N);fillQ(u,shortlist);fillQ((u+1)%N,shortlist);')
rep('}else if(!propose(s,rng,m,shortlist))continue;','''}else if(shortlist && int((rng.s>>60))<mode+fq){
   if(!quick(s,rng,m))continue;
  }else if(!propose(s,rng,m,shortlist))continue;''')
Path('lab.cpp').write_text(s)
