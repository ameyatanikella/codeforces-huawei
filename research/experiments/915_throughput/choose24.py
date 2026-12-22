from stats24 import read
scores={}
for panel,arms in [('screen24','246'),('light24','1357')]:
 d=read(panel)
 assert len(d)==28
 for a in arms:
  scores[a]=sum(r[a][0]-(r['base'][0]+r['rep'][0])/2 for r in d.values())/4
print(max(scores,key=scores.get))
