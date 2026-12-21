from pathlib import Path
s=Path('stats.py').read_text().replace("show([k for k in a if not k[0].startswith('proxy')],'unplanted')","show([k for k in a if k[0] in ['block','mix','risk','tight','ind']],'unplanted')\n  show([k for k in a if k[0] in ['gain','hazard','budget','ties','roles']],'controlled')\n  show([k for k in a if k[0].startswith('proxy') or k[0] in ['block','mix','risk','tight','ind']],'profile+unplanted')").replace('  if not keys:return','  if not keys:return')
Path('stats.py').write_text(s)
