import sys,re,subprocess as sp
o=sp.run(['python3','stagedoe.py',sys.argv[1]],capture_output=True,text=True).stdout.split('\n');print(o[0]);k=int(sys.argv[2]) if len(sys.argv)>2 else 24;R=[]
for l in o[1:]:
    m=re.search(r'^\s+(\S+)\s+(\S+)\s+slope (\S+) t\s*([-+0-9.]+)\s+bend (\S+) t\s*([-+0-9.]+)',l)
    if m:R.append((abs(float(m[4])),m.groups()))
R.sort(reverse=True)
for a,g in R[:k]:print('%-10s %-22s slope %s t %s  bend %s t %s'%g)
B=sorted(R,key=lambda r:-abs(float(r[1][5])))[:8];print('largest bends:',', '.join(f'{g[0]} {g[4]} (t {g[5]})' for _,g in B))
