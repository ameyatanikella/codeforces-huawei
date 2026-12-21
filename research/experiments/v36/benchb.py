from pathlib import Path
s=Path("bench.py").read_text().replace("arms=['v20','v27b']+other","arms=['v20','v27b','v36']+other")
assert all(a!='v36' for a in __import__('sys').argv[4:])
exec(s)
