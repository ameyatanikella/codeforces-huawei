from pathlib import Path
import time,sys
r=Path('research/results/v44')
q=r/sys.argv[1]
done=int(sys.argv[2])
while not q.exists() or q.read_text().count('valid: yes')<done:time.sleep(3)
while Path('bin/v44_study/ongoing-diagnostic').exists():time.sleep(1)
print('Completed',q,flush=True)
