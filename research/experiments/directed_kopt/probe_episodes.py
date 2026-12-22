from sampleepisodes import *
from episodewalk import build
def verify_probe():
 z=generate();n='lkepisodebench';write(n,z)
 if not(g/n).exists():cc(n)
 where=j/'eventprobe.dat'
 items=list(pools(False))
 for idx,at in [(0,.244),(1,.674),(2,.418),(3,.52)]:
  row=items[idx]
  run=sp.run([g/n],input=pack(row),capture_output=True,env=dict(os.environ,ROUTE_TL='1.65',FEATURE_PATH=str(where),TARGET_FRAC=str(at)))
  print(run.returncode,run.stdout[:85],run.stderr[:70])
  assert run.returncode==0 and run.stdout.startswith(b'episodes ')
  assert int(run.stdout.split()[3])==(row[0]['n']-1)*len(row[2])
 for name,z in [('laterfeaturecheck',build(dry=True)),('earlyfeaturecheck',likelihood.build())]:
  p=write(name,z)
  sp.run(['g++-16','-std=c++23','-fsyntax-only',p],check=True)
 print('passes syntax checks')
if __name__=='__main__':verify_probe()
