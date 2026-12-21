from pathlib import Path
exec(Path("arcrun.py").read_text().replace("b=='trellis'","b=='spectra'"))
