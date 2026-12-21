from pathlib import Path
names=Path('orbit.py').read_text().split("names='",1)[1].split("'",1)[0].split()
assert len(names)==37
