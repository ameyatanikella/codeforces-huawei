from pathlib import Path
s=Path('barrier_pack.py').read_text()
s=Path('fixed.py').read_text().split("s='\\n'.join")[0]+'# A precedence conflict'+s.split('# A precedence conflict',1)[1]
s=s.replace('int trials=broken?16:span?(top?nextK:18):0;', 'int trials=broken?16:span?nextK:0;').replace('  bool top=depth==prevDepth;', '  int u=s.p[g-1]').replace('     prevDepth=fraction<origin?0:min(layers,1+int(layers*(fraction-origin)/.28));','     prevDepth=fraction>=origin?layers:0;')
Path('repair_fixed.py').write_text(s)
