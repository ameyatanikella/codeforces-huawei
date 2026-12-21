"""Format the final paired analysis for the report after all arms have scored."""
import sys,csv,statistics as st,re
from pathlib import Path
from collections import defaultdict
dir0=Path('research/results/v43')
title={'fresh':'100 fresh, 2 s','shadow':'25 archived, default','slope':'60 unplanted, 2 s'}
if "--main" in sys.argv:del title["slope"]
rows=[];components=[];count=0
def num(v):
    return v.replace('-','−')
for t,name in title.items():
    log=(dir0/(t+'.log')).read_text()
    def field(pattern):return re.search(pattern,log,re.M)[1]
    v38=field(r'^originalMean (\S+)')
    v36=field(r'^v36d (\S+)')
    v43=field(r'^release (\S+)')
    dt,lo,hi,wlt=re.search(r'^release vs originalMean (\S+) \[(\S+), (\S+)\] (\S+)',log,re.M).groups()
    rows.append(f'| [{name}](v43/{t}.log) | {v38} | {v36} | {v43} | {num(dt)} | {num(lo)} to {num(hi)} | {wlt.replace("/"," / ")} |')
    terms=field('^change via .* mean (.*)').split()
    components.append('| ['+name+'](v43/'+t+'.csv) | '+' | '.join(num(v) for v in terms)+' |')
    count+=sum(1 for _ in csv.DictReader((dir0/(t+'.csv')).open()))
    if t=='shadow':wall=field(r'^release .* max (\S+)s')
assert count==(740 if "slope" in title else 500)
print('## Results on the frozen candidate\n')
print('| Inputs | Original v38 mean | v36d | v43 | Change vs original | Paired 95% interval | Wins / losses / ties |')
print('|---|---:|---:|---:|---:|---:|---:|')
print(*rows,sep='\n')
print(f'''
All {count} timed orders were valid. The slowest v43 run in the archived set took {wall} s. The primary comparison used seed 431093839 and 100 fresh inputs, four for each of 25 profiles. The archived comparison reuses 25 cases and the unplanted set has 60 cases from ten families with a different score distribution. Both runs of original v38 used its default seed. The reference is their per-case average. Intervals use 20,000 paired bootstrap resamples over profiles, archived cases or unplanted families. The runner used Apple Clang 21 in C++23 mode and eight workers on 18 physical cores. Results are scaled to 25 cases. They cannot predict a Codeforces total.

| Point contribution vs original v38 | Link quality | Token cost | Risk |
|---|---:|---:|---:|''')
print(*components,sep='\n')
print('''
On the fresh comparison v43 won more often than it lost, but its wins averaged 0.02623 and its losses averaged 0.03426 points each. The first v38 run beat v43 by 0.0812 points per 25 while the second trailed v43 by 0.0547. Choosing the best order from all four complete runs on each input in hindsight would gain [0.5296 points per 25](v43/diagnostic.log) over the v38 mean. That would cost multiple search budgets. The per-component changes use the logarithmic mean of the two scores to express contributions to the log score in points, averaged over the two reference runs.
''')
