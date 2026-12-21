from pathlib import Path
s=Path('bench.py').read_text().replace('for x in paths:',"for x in [j for j in paths if int(j.stem.split('_N')[1])>=200][:10]:")
exec(s)
