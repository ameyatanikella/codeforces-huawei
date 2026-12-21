from pathlib import Path
import os,sys
base=Path(os.environ['D'])
def rep(a,b):
 global s
 assert s.count(a)==1,(a,s.count(a))
 s=s.replace(a,b)
def cut(a,b,t=''):
 global s
 i=s.index(a);s=s[:i]+t+s[s.index(b,i):]
s=Path(os.environ['S']).read_text()
def pocket():
 rep('// Parse nested',Path('pocket.inc').read_text()+'\n// Parse nested')
 rep('double cutoff=.925,until=.974;', 'double cutoff=atof(envs("CUT",".76")),until=cutoff+.025;')
 rep('const double f=.949;', 'const double f=cutoff+.014;')
 rep('const double maomStop=TL*0.985;', '''if(N>=50&&!BEST.p.empty())pockets(cur,rng,TL*.979);
   const double maomStop=TL*0.985;''')
out=sys.argv[1]
if out=='p1':pocket()
else:exec(Path(out+'.py').read_text())
(base/(out+'.cpp')).write_text(s)
