# Independent runs + merge, vs one long run (Dec 21)
Instruction-count clock (g++-16), unit = one judge-equivalent run (TL 1.0). Families p07/p13/p20/p24 left out (little headroom), so multiply by 21/25 for a full-set estimate.
Points per 25, paired against one normal run (L1). scale.py: 63 cases; low.py and grid.py: 84 cases.
- s*.csv 4x/8x compute, l*.csv 1x/2x with external donors, g1.csv 1x/2x built in (popx.cpp from mkpop.py).
- Summaries: `python3 cmp.py L1 s*.csv`, `python3 cmp.py L1 l?.csv`, `python3 cmp.py L1 g1.csv`.

## Shared hot phase + branches (branch.cpp from mkbranch.py), Dec 21 22:20
TL 1.5 (about hyb3e speed), 84 cases, 1 seed, arms in b1.arms, results b1a.csv + b1b.csv: `python3 cmp.py L b1a.csv b1b.csv`.
