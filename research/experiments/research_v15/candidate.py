from pathlib import Path as P
s=P('worm.cpp').read_text()
s=s.replace('v14, chain refinement after the v13 search','research only, moving gap during annealing').replace('// Env: ROUTE_TL, ROUTE_RNG, ROUTE_VERBOSE. Submit the output of make_submit.py with --dedent --compact.','// V15 experiment. Compare with V14 before choosing a release.')
a=s.index('    int freq=atoi(')
b=s.index('// Start afresh',a)
s=s[:a]+'''    constexpr int freq=512, length=128, restore=2;
    constexpr double cut=1.0, temp=0.72;
    '''+s[b:]
P('gap_experiment.cpp').write_text(s)
