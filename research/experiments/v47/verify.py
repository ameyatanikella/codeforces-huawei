"""Same clock calls, same compiled decision stream, with normalized local names."""
from pathlib import Path
import sys,subprocess,hashlib,json,os,re
from concurrent.futures import ThreadPoolExecutor
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parent/'v36'))
from packseq import tokens
b=Path('bin/v47_study')
def body(source):
 return source[source.index('struct RNG'):]
def macros(s):
 rules={a:tokens(v) for a,v in re.findall(r'^#define (\w+) (.*)$',s,re.M)}
 def expand(seq):
  for t in seq:
   if t in rules:yield from expand(rules[t])
   else:yield t
 return tuple(expand(tokens(s[s.rindex('\n#define '):].split('\n',2)[2])))
def clock(s):
 i=s.index('#if defined(_WIN32)')
 j=s.index('#endif',s.index('#endif',i)+6)+6
 return s[:i]+'''static double elapsed(){
 static unsigned calls=0;
 return (++calls)*.00039;
}
'''+s[j:]
def compile_arm(q):
 tag,src=q
 f=b/(tag+'.cpp');f.write_text(clock(src))
 subprocess.run(['g++','-O3','-march=native','-std=c++23',f,'-o',b/tag],check=True)
def main(name):
 text=(b/(name+'_readable.cpp')).read_text();short=(b/(name+'.cpp')).read_text()
 rename=json.loads((b/(name+'.edits')).read_text())[1]
 assert macros(short)==tuple(rename.get(t,t)for t in tokens(body(text)))
 assert tokens(clock(text).split('struct RNG')[0])==tokens(clock(short).split('#define')[0])
 print('Matched expanded solver tokens,',len(rename),'identifier substitutions')
 builds={'clockLong':text,'clockShort':short}
 for k in ('v38_original','v36d'):
  builds['clock'+k]=Path('versions/compact/'+k+'.cpp').read_text()
 folders=b/'parity';folders.mkdir(exist_ok=True)
 with ThreadPoolExecutor(3) as pool:list(pool.map(compile_arm,builds.items()))
 def test(f):
  def run(t):
   dst=folders/(f.stem+'.'+t+'.out')
   r=subprocess.run([b/t],input=f.read_bytes(),capture_output=True,check=True)
   assert not r.stderr
   dst.write_bytes(r.stdout)
   score=subprocess.check_output([b/'scorer',f,dst])
   return r.stdout,score
  v=[run(t)for t in builds]
  assert v[0]==v[1],f
  return f.name,hashlib.sha256(v[0][0]).hexdigest(),v[0][1].split()[-1].decode()
 files=sorted(Path('research/tests/ex').glob('*.in'))+sorted((b/'dev').glob('*_s01_*.in'))
 with ThreadPoolExecutor(3)as pool:
  for x in pool.map(test,files):print(*x)
 print(len(files),'cases with identical orders and scores. Both controls validated.')
if __name__=='__main__':main(sys.argv[1])
