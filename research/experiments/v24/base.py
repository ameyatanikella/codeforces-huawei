from pathlib import Path
s=Path('../v23/release.cpp').read_text()
def rep(a,b):
 global s
 assert s.count(a)==1,(s.count(a),a)
 s=s.replace(a,b)
def cut(a,b,t=''):
 global s
 i=s.index(a);j=s.index(b,i)
 s=s[:i]+t+s[j:]
def pre(a,b):rep(a,b+'\n'+a)
def put(f):Path(f).write_text(s)
def start():
 rep(' const double factor=1.25,initprice=.58;', ' const double factor=atof(envs("FAC","1.25")),initprice=atof(envs("EXTRA",".58"));')
 rep(' const int chance=4, GRate=256;', ' const int chance=atoi(envs("FAN","4")), GRate=atoi(envs("RATE","256"));')
 rep(' const int mode=2,width=4,bias=6;', ' const int mode=atoi(envs("MODE","2")),width=4,bias=6;')
 rep(' const int fq=13;', ' const int fq=15-mode;')
 rep(' double cutoff=.905,until=.963;', ' double cutoff=atof(envs("CUT",".905")),until=.963;')
 rep(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr," %ld/%ld",iters,accepted);\n BADN=0;\n}')
start()
