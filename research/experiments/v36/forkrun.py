from pathlib import Path
s=Path("arcrun.py").read_text().replace("if b=='trellis'","if b=='forks'").replace('ARCHIVE=', 'PROBES=').replace("exec(Path(\"bench.py\").read_text().replace","exec(Path(\"bench.py\").read_text().replace(\"'v20','v27b'\",\"'v20','v27b','v36'\").replace")
exec(s)
