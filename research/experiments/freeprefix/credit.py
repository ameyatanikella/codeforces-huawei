from pathlib import Path
D=Path(__file__).parent
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s[:s.index('static void anneal(')]+(D/'credit.inc').read_text()+s[s.index('// A beam over arbitrary ordered prefixes'):]
s=s.replace('anneal(cur,rng,TL*(N<50?.962:cutoff),.7);','creditSearch(cur,rng,TL*cutoff);')
s=s.replace('Multi-Agent Collaboration Routing v38.','Finite-credit route search.')
Path('research/sources/former_names/solver_finitecredit.cpp').write_text(s)
