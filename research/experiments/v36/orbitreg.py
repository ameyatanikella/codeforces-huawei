from pathlib import Path
exec(Path('gridreport.py').read_text().replace('from surface import', 'from orbitsurface import'))
