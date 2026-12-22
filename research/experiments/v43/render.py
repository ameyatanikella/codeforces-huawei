import subprocess as sp,sys
from pathlib import Path
p=Path('research/results/analyses/v43_analysis.md')
s=p.read_text()
i=s.index('## Judge results before v43')
header=s[:s.index('## Results on the frozen candidate') if '## Results on the frozen candidate' in s else i]
table=sp.check_output([sys.executable,'research/experiments/v43/evaluate.py',*sys.argv[1:]],text=True)
p.write_text(header+table.rstrip()+'\n\n'+s[i:])
