from pathlib import Path
w=Path('/tmp/routing_direction_940');s=(w/'dual_experiment.cpp').read_text();p=s.index('static void dualCandidates(');s=s[:p]+(w/'cost_candidates.inc').read_text()+s[p:]
s=s.replace('if(cm)dualCandidates(cm);','if(cm>=4)costCandidates(cm);else if(cm)dualCandidates(cm);');(w/'cost_experiment.cpp').write_text(s)
