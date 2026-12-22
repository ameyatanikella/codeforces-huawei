from pathlib import Path
import sys
s=Path('research/sources/former_names/solver_summit.cpp').read_text()
def change(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
def inject(a,b):change(a,b+'\n'+a)
def env(name,d,typ='double'):
 inject('static void anneal(', f'') if False else None
 return ('atoi' if typ=='int' else 'atof')+'(envs("'+name+'","'+str(d)+'"))'
def output(name):Path('bin/stride/'+name+'.cpp').write_text(s)
if __name__=='__main__':
 for name in sys.argv[2:]:exec((Path(__file__).parent/(name+'.py')).read_text())
 output(sys.argv[1])
