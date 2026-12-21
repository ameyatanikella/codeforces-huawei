exec((Path(__file__).parent/'replay.py').read_text())
start=s.index('  sweep(x,t+.6,10);')
end=s.index('  if(!validOrder(x.p)',start)
s=s[:start]+'''  makeCandidates();
  int cnt=0;
  while(elapsed()<t+.10)weave(x,rng,t+.10),++cnt;
'''+s[end:]
