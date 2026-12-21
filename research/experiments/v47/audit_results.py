from pathlib import Path
import hashlib,json,collections,sys,statistics as st,csv,subprocess
b=Path('bin/v47_study')
d=Path('research/results/v47')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def audit(tag,seen):
 meta=json.loads((b/tag/'manifest.json').read_text())
 folder=Path(meta['input'])
 assert all(sha(folder/(n+'.in'))==h for n,h in meta['inputs'].items())
 if tag in ('confirm','shadow','choice','ind2','feedback','validIndex','validnew'):
  assert not seen.intersection(meta['inputs'].values())
  seen.update(meta['inputs'].values())
 assert all(sha(b/('v38_original' if a=='repeat' else a.split(':')[0]))==h for a,h in meta['hashes'].items())
 assert sha(b/'scorer')==meta['scorer']
 records=list(csv.DictReader((d/(tag+'.csv')).open()))
 results={(r['name'],r['arm']) for r in records}
 assert len(results)==len(records)==len(meta['inputs'])*len(meta['arms'])
 changes=collections.defaultdict(list)
 for r in records:
  name,a=r['name'],r['arm']
  dest=b/tag/(name+'.'+str(meta['arms'].index(a)))
  assert sha(Path(str(dest)+'.out'))==r['digest']
  if a.startswith('jump')and int(name.split('_N')[1])>=150:
   changes[a].append(int(Path(str(dest)+'.log').read_text().split()[-1]))
 print(tag,len(records),'hashes verified,',collections.Counter(r['status']for r in records))
 for a,q in changes.items():print(a,'mean whole-route changes',round(st.mean(q),2))
if __name__=='__main__':
 seen=set()
 for tag in sys.argv[1:]:audit(tag,seen)
 print('Distinct inputs',len(seen))
