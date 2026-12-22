"""Run a frozen single-file solver on fresh panels without altering the v34 study."""
from pathlib import Path
import os,sys,shutil,subprocess as sp,hashlib,json,csv,argparse,re
here=Path(__file__).resolve().parent
project=here.parents[2]
def prepare(dest,source,stream):
 if not 1<=stream<=500000:raise ValueError('Use a fresh positive stream identifier in 1..500000')
 if source.suffix != '.cpp' or not re.fullmatch(r'[a-zA-Z][a-zA-Z0-9_]*',source.stem)or source.stem in ('v27b','v20','repeat','score','trial','normal','test','full','dev','run','fair','stats','panels','verify','scorer_reference'):raise ValueError('Use a versioned .cpp name such as v35.cpp')
 raw=source.read_bytes().replace(b'\r\n',b'\n')
 if len(raw)+raw.count(b'\n')>65536:raise ValueError('Source exceeds 65536 bytes with CRLF')
 dest.mkdir(parents=True,exist_ok=False)
 for f in ('run.py','fair.py','gen_param.py','targets.json','picks1x.json','picks2.json','gate.md'):
  shutil.copyfile(here/f,dest/f)
 for k in ('panels','stats','verify'):
  s=(here/(k+'.py')).read_text()
  if k=='panels':
   s=s.replace('seed=340393217+',f'seed={340393217+stream*4000003}+')
  else:
   s=s.replace("'v34'",repr(source.stem)).replace('*(6 if tag==\'trial\'else 4)','*4')
  (dest/(k+'.py')).write_text(s)
 for name in ['v20','v27b']:shutil.copyfile(project/f'versions/compact/{name}.cpp',dest/(name+'.cpp'))
 shutil.copyfile(project/'scorer/local_scorer.cpp',dest/'scorer_reference.cpp')
 shutil.copyfile(source,dest/(source.stem+'.cpp'))
 for file in dest.glob('*.py'):compile(file.read_text(),file.name,'exec')
def execute(dest,label,stream):
 os.chdir(dest);os.environ['BINDIR']=str(dest)
 for k in list(os.environ):
  if k.startswith('ROUTE_')or k in ('ORDERS','DOSE','LOG'):os.environ.pop(k)
 def call(*args):sp.run(args,check=True)
 def script(name,*args):call(sys.executable,name+'.py',*args)
 cxx=os.getenv('CXX','g++')
 for name in ('v20','v27b',label):call(cxx,'-O3','-march=native','-std=c++20',name+'.cpp','-o',name)
 call(cxx,'-O2','-std=c++17','scorer_reference.cpp','-o','score')
 script('panels','1','2')
 paths=[p for p in dest.iterdir()if p.suffix in ('.json','.py','.cpp','.md')]
 hashes={p.name:hashlib.sha256(p.read_bytes()).hexdigest()for p in paths}
 (dest/'locked.json').write_text(json.dumps(dict(stream=stream,label=label,sha256=hashes),indent=1))
 for tag,split,tl in [('trial','test','2'),('normal','full','default')]:
  script('run',tag,split,tl,'v20,v27b,repeat,'+label)
  script('fair',tag,split,tl)
 script('stats','trial_fair','normal_fair')
 script('verify')
 assert all(hashlib.sha256((dest/k).read_bytes()).hexdigest()==v for k,v in hashes.items())
 print('See',dest/'comparison.csv')
if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__)
 p.add_argument('source',type=Path);p.add_argument('stream',type=int)
 p.add_argument('new_directory',type=Path)
 p.add_argument('--prepare-only',action='store_true')
 a=p.parse_args();src=a.source.resolve();dest=a.new_directory.resolve()
 prepare(dest,src,a.stream)
 if not a.prepare_only:execute(dest,src.stem,a.stream)
