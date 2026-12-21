from pathlib import Path
D=Path(__file__).parent
s=(D/'three.inc').read_text()
s=s.replace('  int patience=', '''  unsigned fourRate=atoi(envs("FOUR","115"));
  int length=atoi(envs("LENGTH","7"));
  int patience=''')
s=s.replace('   int t;',(D/'exchange.inc').read_text()+'   int t;')
(D/'guide.inc').write_text(s)
