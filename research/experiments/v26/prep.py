from pathlib import Path
s=Path('freeze.py').read_text().replace("'MERIT':'.65','WR':'.92'","'MERIT':'0','WR':'.9','ALT':'1'").replace('alternate=0;pruneLoop=1;', 'alternate=1;pruneLoop=1;')
s=s.replace("rep('   if(alternate&&limit==n)z=z/2+(z%2?limit:0);\\n','')", """rep('   if(alternate&&limit==n)z=z/2+(z%2?limit:0);','''   // Interleave forward and backward requests instead of spending
   // the final partial round only on outgoing links.
   if(limit==n)z=z/2+(z%2?limit:0);''')""")
Path('pack.py').write_text(s+'# Macro aliases'+Path('../v25/pack.py').read_text().split('# Macro aliases')[1])
