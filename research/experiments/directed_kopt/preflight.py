"""Catch identical releases even when local version names differ."""
from common import *
def prior(arm):
 p=root/'versions/compact'/(arm+'.cpp')
 x=p.read_bytes()
 code=b''.join(x.split())
 text_hash=hashlib.sha256(x).hexdigest()
 done={r[-1]:r[:3]for r in csv.reader((f/'official.tsv').open(),delimiter='\t')if len(r)>=6}
 seen=[]
 for q in (root/'versions/compact').glob('*.cpp'):
  if q==p:continue
  y=q.read_bytes()
  if b''.join(y.split())!=code:continue
  seen.append([q.stem,done.get(hashlib.sha256(y).hexdigest())])
 if text_hash in done and all(co!=done[text_hash]for _,co in seen):seen.append([arm,done[text_hash]])
 return seen
def checkrelease(arm):
 p=root/'versions/compact'/(arm+'.cpp')
 b=p.read_bytes()
 assert b==(g/(arm+'.cpp')).read_bytes()
 body=(root/'research/sources/former_names'/('solver_'+arm+'.cpp')).read_text()
 assert not any(w in body for w in ['STUDY','abort();','SYNTHETIC_REFERENCE','FEATURE_PATH','episodeLabels','fprintf(stderr','getenv("SAVE")'])
 assert len(b)+b.count(b'\n')<=65536
 seen=prior(arm)
 assert len(seen)==0,(arm,'repeat source',seen)
 print(arm,'checked',len(b)+b.count(b'\n'),'CRLF bytes',digest(p)[:16])
if __name__=='__main__':
 for arm in sys.argv[1:]:checkrelease(arm)
