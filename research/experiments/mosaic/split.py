c=(d/'split.inc').read_text()
s=s.replace('int main(){',c+'\nstatic Split tiles;\nint main(){')
a=s.index('   double cutoff=.82;')
b=s.index('  State s=BEST.p.empty()?cur:BEST;',a)
s=s[:a]+'''   tiles.solve(cur,rng,TL*.945);
  }
'''+s[b:]
s=s[:s.index('static void anneal(')]+s[s.index('static void polish('):]
