from pathlib import Path
import sys
d=Path(__file__).parent
main=(d.parent/'aurora/locked_stats.py').read_text().split('def make():')[0]
exec(main.replace("'locked100'","folder").replace("'lockedpair'","tag"))
for tag in sys.argv[1:]:
 folder=(b/tag/'cmd.txt').read_text().splitlines()[0].split()[2]
 rec=defaultdict(dict)
 for v in load(tag):
  key=int(v['seed']),v['arm'];f=v['case'];assert key not in rec[f];rec[f][key]=v
 for f,res in rec.items():check(f,res)
 print(tag,sum(map(len,rec.values())),'verified',flush=True)
