"""Locked final comparison, no changes or model selection on this draw.
One new RNG for inputs, four solver seeds and four siblings per family."""
from pathlib import Path
import json,sys,hashlib,subprocess
sys.path.insert(0,'research/tools')
from cfbench.families import generate,load_config
d=Path(__file__).parent
b=Path('bin/stride')
if __name__=='__main__':
 z=load_config()
 label='locked100'
 out=b/label
 for f,h in [('tempo','463b5191d0b2a78a8560ad1b34f0f515c1b2b68dcf3dd1801c72d02ad5a05dae'),('gemini402751221','9396edeb2ce7a476ec477e5cfe34f79292a0d6733e178b3a40592439c1c4b90e')]:
  assert hashlib.sha256(Path('versions/compact',f+'.cpp').read_bytes()).hexdigest()==h
 # Both packed releases use the same diagnostic CPU clock on this Mac.
 subprocess.run([sys.executable,d/'measure.py','temporelease:versions/compact/tempo.cpp'],check=True)
 assert hashlib.sha256((b/'gemtest-cpu').read_bytes()).hexdigest()=='b09b2b5e72319fdb033cc2a08e846e75964a776cfd4e6dbe3b0dee9f3a056f9a'
 generate(z,6802574431394,4,out,7)
 prior=['development','heldout','fresh','reserve','check','prospect','forkset','levelset','verifyset','tidalset','harborset']
 data=(out/'manifest.json').read_text()
 a=[row for k in prior for row in json.loads((d/(k+'.json')).read_text())['cases']]+json.loads(data)['cases']
 for k in ['seed','sha']:assert len(set(row[k]for row in a))==len(a)==650
 (d/'finals_draw.json').write_text(data)
 subprocess.run([sys.executable,d/'four.py','lockedpair',label,'2.0','tempo:temporelease-cpu','gem:gemtest-cpu'],check=True)
