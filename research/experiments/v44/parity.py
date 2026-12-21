from panel import *
def test(tag,*names):
 data=collections.defaultdict(dict)
 for r in csv.DictReader((d/(tag+'.csv')).open()):
  assert r['status']=='OK',r
  data[r['name']][r['arm']]=r
 assert data
 for arm in names:
  a,c=(arm,arm+'_readable')if arm!='v38_original'else ('v38_original','counter')
  for k,q in data.items():
   assert q[a]['digest']==q[c]['digest'],(a,k)
   assert q[a]['score']==q[c]['score'],(a,k)
  print(a,len(data),'identical routes and scores')
if __name__=='__main__':test(*sys.argv[1:])
