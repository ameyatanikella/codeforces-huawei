from pathlib import Path
import sys
name=sys.argv[1]
steps={
 'window':'''cut('static int distant,lengths,limitF;', 'static int stepK;')
cut('  int trials=(span?limitF:0)+2*distant*lengths;', '    int z=(t>>1)%span;', """  int trials=span?30:0;
  for(int t=0;t<trials;t++){
   Move h;
   {
""")
rep(' distant=3;lengths=1;limitF=30;', '')''',
 'opposite':'''cut('    // Early rejection may have left the penalty estimate incomplete.', '    continue;')
cut(' const int odds=8;', ' const double lose=2.4;')''',
 'late':'''rep(' distant=3;lengths=1;limitF=30;', ' distant=3;lengths=0;limitF=30;')
rep('fraction=frac;', 'fraction=frac;lengths=frac>=.62;')''',
 'both':'''rep(' distant=3;lengths=1;limitF=30;', ' distant=3;lengths=0;limitF=30;')
rep('fraction=frac;', 'fraction=frac;lengths=frac>=.72;limitF=lengths?24:30;')
rep('relaxAt=.46;', 'relaxAt=.72;')''',
 'compact':'''rep(' distant=3;lengths=1;limitF=30;', ' distant=5;lengths=1;limitF=20;')
rep('relaxAt=.46;', 'relaxAt=.8;')'''
}
p=Path('pack_d.py')
p.write_text(Path('head_d.py').read_text()+steps[name]+'\n'+Path('tail_d.py').read_text())
