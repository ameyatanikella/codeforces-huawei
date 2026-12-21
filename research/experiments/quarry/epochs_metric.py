from pathlib import Path
import statistics as st,sys
d=Path("bin/quarry")/sys.argv[1]
for key in sorted({f.stem.split('_')[0] for f in d.glob("*.log")}):
 v=[list(map(float,line.split()[1:])) for f in d.glob(key+"_*.log") for line in f.read_text().splitlines() if line.startswith("epochs ")]
 if v:print(key,len(v),*[round(st.mean(c),4) for c in zip(*v)])
