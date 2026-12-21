from pathlib import Path
exec(Path("bench.py").read_text().replace('binary=str(base/b)',"""binary=str(base/b)
 if b=='trellis':cfg.append('ARCHIVE='+str(out.with_suffix('.bin')))"""))
