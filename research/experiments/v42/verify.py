"""Prove token identity and compare executions with a synthetic, repeatable timer."""
from pathlib import Path
import subprocess,sys,re,hashlib,os
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parent/'v36'))
from packseq import tokens
bin=Path('bin/v42_study')
standard=os.getenv('VERIFY_STD','c++23')
assert standard in ('c++20','c++23')
def build(path):
    subprocess.run(['g++','-O3','-march=native','-std='+standard,path,'-o',path.with_suffix('')],check=True)
readable,compact=[Path(p).read_text() for p in sys.argv[1:3]]
start='struct RNG'
def body(source):
    return source[source.index(start):]
def macros(s):
    rules={a:tokens(b) for a,b in re.findall(r'^#define (\w+) (.*)$',s,re.M)}
    def expand(seq):
        for t in seq:
            if t in rules: yield from expand(rules[t])
            else:yield t
    return tuple(expand(tokens(s[s.rindex('\n#define '):].split('\n',2)[2])))
assert macros(compact)==tokens(body(readable))
def clock(s):
    # Only the test clock changes, leaving both real search implementations intact.
    i=s.index('#if defined(_WIN32)')
    j=s.index('#endif',s.index('#endif',i)+6)+6
    return s[:i]+'''static double elapsed(){
 static unsigned calls=0;
 return (++calls)*.00059;
}
'''+s[j:]
assert tokens(clock(readable).split('struct RNG')[0])==tokens(clock(compact).split('#define')[0])
print('All search tokens agree after macro expansion.',flush=True)
for i,src in enumerate([readable,compact]):
    filename=bin/f'fixed{i}.cpp'
    filename.write_text(clock(src))
    build(filename)
solvers=[bin/'v36d',bin/'fixed0',bin/'fixed1']
control=Path('versions/compact/v36d.cpp').read_text()
(bin/'reference_fixed.cpp').write_text(clock(control))
build(bin/'reference_fixed.cpp')
solvers[0]=bin/'reference_fixed'
for j,prior in enumerate(sys.argv[3:]):
    path=bin/('previous_fixed'+str(j)+'.cpp')
    path.write_text(clock(Path(prior).read_text()))
    build(path)
    solvers.append(path.with_suffix(''))
p=bin/'orig_fixed.cpp'
p.write_text(clock(Path('versions/compact/v38_original.cpp').read_text()))
build(p)
solvers.insert(0,p.with_suffix(''))
cases=sorted(Path('research/tests/ex').glob('*.in'))+sorted(Path('bin/v42_study/dev').glob('*_s01_*.in'))
def verify_case(f):
    out=bin/(f.stem+'.fixed.out')
    answers=[]
    for solver in solvers:
        r=subprocess.run([solver],input=f.read_bytes(),capture_output=True,check=True)
        assert not r.stderr,r.stderr
        out.write_bytes(r.stdout)
        score=subprocess.run([bin/'scorer',f,out],capture_output=True,check=True)
        answers.append((r.stdout,score.stdout))
    assert all(a==answers[2] for a in answers[3:]),f
from concurrent.futures import ThreadPoolExecutor
with ThreadPoolExecutor(max_workers=5)as pool:list(pool.map(verify_case,cases))
if len(solvers)>4:print('Identical outputs from previous builds:',*sys.argv[3:])
print(len(cases),'validated inputs with identical readable and compact orders and scores.')

