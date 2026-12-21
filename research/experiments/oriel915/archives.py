import sys,collections,statistics as st
from bench import B,D
data=collections.defaultdict(list)
for f in (B/sys.argv[1]).glob('*_ideas:*.log'):
 row=f.read_text().split()
 if row and row[0]=='archive':data[f.name.split('_ideas:')[1].split('.')[0]].append(list(map(int,row[1:])))
print('mode cases avgSize maxK oldcap newcap attempts fullmatches revWins skipped')
for k,a in sorted(data.items()):
 ar=list(zip(*a));print(k,len(a),round(st.mean(ar[0])),max(ar[1]),*[sum(t)for t in ar[2:]])
