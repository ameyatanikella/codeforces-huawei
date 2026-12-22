from stats24 import read
import sys
d=read(sys.argv[1])
assert len(d)==28
arms=set.intersection(*(set(v.keys()) for v in d.values()))-{'base','rep'}
assert len(arms)==int(sys.argv[2])
print(max(arms,key=lambda a:sum(v[a][0] for v in d.values())))
