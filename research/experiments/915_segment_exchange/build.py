from pathlib import Path

p=Path(__file__).parent
code=(p/'kernel.inc').read_text()
base=Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
s=base.replace('static void polish(State&',code+'\nstatic void polish(State&')
(p/'segments.cpp').write_text(s.replace('w.apply(cur,rng,TL*.98);','w.apply(cur,rng,TL*.955);\n    sampleExchanges(cur,rng,TL*.985);'))
replay=Path('research/experiments/915_allcuts/replay.cpp').read_text()
replay=replay.replace('// For one requested arc',code+'\n// For one requested arc',1)
replay=replay.replace('scanJoins(cur,rng,elapsed()+TL,getenv("CUT_AUDIT"));','sampleExchanges(cur,rng,elapsed()+TL);')
(p/'replay.cpp').write_text(replay)
check=Path('research/experiments/915_allcuts/replay_check.py').read_text()
(p/'replay_check.py').write_text(check)
