from pathlib import Path
d=Path('research/experiments/relay')
s=(d/'phase5.cpp').read_text().replace('int main(){',(d/'groups.inc').read_text()+'\nint main(){').replace('library.solve(budget*.997);','library.solve(min(budget*.97,elapsed()+budget*.068));\n   if(knob("GROUP",1)>0)groups.run(budget*.995);').replace('"WALK",.927','"WALK",.835')
(d/'phase6.cpp').write_text(s)
Path('research/sources/former_names/solver_relay.cpp').write_text(s)
