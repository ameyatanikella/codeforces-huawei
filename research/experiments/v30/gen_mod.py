import sys, json, concurrent.futures as cf
from pathlib import Path
sys.path.insert(0, 'research/experiments/calib')
import gen_param as g

p = Path('research/experiments/research_shadow')
cfg = json.load(open(p/'picks2.json'))
sizes = json.load(open(p/'targets.json'))
base = Path('/tmp/v30_mod')

def make(j):
    group, t, n, seed, params = j
    root = base / group
    root.mkdir(exist_ok=True, parents=True)
    x = root / f'{group}_{t:02}_N{n}.in'
    d = g.parse([f'{k}={v}' for k, v in params.items()])
    x.write_text(g.make(n, str(seed), d))

if __name__ == '__main__':
    jobs = []
    for t in range(1, 26):
        k = str(t); n = int(sizes[k]['N'])
        for r in range(2):
            jobs.append((f'dev{r}', t, n, 300100000 + t + 1013 * r, cfg[k][0]))
        for r in range(4):
            jobs.append((f'conf{r}', t, n, 300500000 + t + 1013 * r, cfg[k][0]))
    with cf.ProcessPoolExecutor(8) as e:
        list(e.map(make, jobs))
    print('Generated', len(jobs), 'modeled instances in /tmp/v30_mod')
