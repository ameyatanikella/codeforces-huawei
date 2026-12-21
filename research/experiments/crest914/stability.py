import csv,statistics as st,sys,collections
from pathlib import Path
folder=Path(__file__).parent
data=collections.defaultdict(list)
for r in csv.DictReader((folder/'round2_verified.csv').open()):
 data[r['candidate']].append(float(r['delta']))
with (folder/'sensitivity.csv').open('w') as f:
 w=csv.writer(f);w.writerow(['candidate','delta25','without_top_win25','without_top_loss25','trimmed_5pct25','largest_win','largest_loss'])
 for k,z in sorted(data.items()):
  z.sort()
  values=[st.mean(x)*25 for x in (z,z[:-1],z[1:],z[5:-5])]+[z[-1],z[0]]
  row=[k]+[round(v,5) for v in values]
  w.writerow(row);print(*row)
