from pathlib import Path
import re
d=Path(__file__).parent
data=(d/'etaprice100.log').read_text()
assert '500 valid outputs' in (d/'price_verified.log').read_text()
def score(k):
 row=next(ln.split() for ln in data.splitlines() if ln.startswith(k+' '))
 return row[2].replace('-','−')+' ± '+row[3].strip('()')
doc=Path('research/results/analyses/launch.md')
s=doc.read_text()
a=s.index('## Additional validation and reproduction')
title='## Temporary transaction weights'
if title in s:s=s[:s.index(title)]+s[a:];a=s.index('## Additional validation and reproduction')
text=f"""## Temporary transaction weights

The [pilot](../experiments/launch/weightwide.log) for a second early search rule gained 0.0405 per wide case with nine wins on 12 inputs. The solver temporarily damped the influence of larger jobs on both sides of each pairwise token charge. It preserved a separate feasible solution under the true charges and restored the exact inputs by 45% of the main search. Only complete solutions with the original data contribute to the score.

The [100-case development comparison](../experiments/launch/etaprice100.log) measured {score('ember')} per 25 for [Ember](../sources/former_names/solver_ember.cpp), and {score('fireline')} for [Fireline](../sources/former_names/solver_fireline.cpp), which adds the Sundial cost model. Neither earned promotion. [Rescoring](../experiments/launch/price_verified.log) covered all 500 outputs. [Fixed-work validation](../experiments/launch/stageeq.log) matched 27 pairs per build. These two sources remain experimental.

"""
doc.write_text(s[:a]+text+s[a:])
missing=[x for x in re.findall(r'\]\(([^)]+)\)',doc.read_text()) if not (doc.parent/x).exists()]
assert not missing,missing
print(text.splitlines()[-2][:300])
