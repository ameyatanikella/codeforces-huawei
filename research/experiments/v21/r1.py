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
insert('static void anneal(',Path('batch.inc').read_text())
insert(' const bool adapt=N>=20', ''' const int mode=atoi(envs("MODE","0")),width=atoi(envs("WIDTH","5"));
 const double factor=atof(envs("FACTOR","1")),initprice=atof(envs("EXTRA","1"));
 if(mode) initTwo(s);''')
rep('double target=(shortlist?', 'double target=factor*(shortlist?')
rep('price=1.0+extra*','price=1.0+initprice*extra*')
rep('if(!propose(s,rng,m,shortlist))continue;', '''if(mode && shortlist && (rng.next()>>60)<(unsigned)mode){
   if(!twoSide(s,rng,m,width,price,invT))continue;
  }else if(!propose(s,rng,m,shortlist))continue;''')
rep(' BADN=0;\n}', ''' if(getenv("LOG"))fprintf(stderr," it%ld a%ld adj%.3f ",iters,accepted,adj);
 BADN=0;
}''')
Path('lab.cpp').write_text(s)
