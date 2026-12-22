from workshop import *
import twill,outrigger,glacier,json,csv
def build():
 labels=['hinged','aging']
 for x in ('dev','reserve'):
  r={q['arm']:q for q in csv.DictReader(open(d/('cordage_'+x+'.csv')))}
  assert all(float(r[s]['effect'])>0 for s in labels)
  assert all(float(r['hinged'][k])>0 for k in ('panel1','panel2'))
 k=twill.make(dunlin(),labels)
 # Unchanged acceptance and repair branches, different way of obtaining
 # the requested pair. Use the same cohort of candidate cuts as Peafowl.
 s=twill.make(glacier.adapt(dunlin(),53),['hinged'])
 return dict(kori=k,spinetail=s)
if __name__=='__main__':
 batch=build()
 if 'release' in sys.argv:
  release(batch,level=618,goal=65970)
 else:print({k:len(z)for k,z in batch.items()})
