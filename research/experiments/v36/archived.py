from pathlib import Path
s=Path('cabling.py').read_text().replace("'fabric'","'refused'")
exec(s)
