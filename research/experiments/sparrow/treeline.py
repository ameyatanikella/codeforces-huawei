"""Phases of Dunlin. Use sibling 0. Sibling 1 belongs to Firelight."""
from workshop import *
from conifer import nene,kea,puffbird
def build():
 sp.check_call([sys.executable,d/'conifer.py'])
 release_choices={'nene':nene(),'kea':kea(),'puffbird':puffbird()}
 for a,z in release_choices.items():
  assert not (b/(a+'.cpp')).exists()
  assert z!=dunlin()and 'conifer' not in z
  squeeze(a,z,565,67400)
 sp.check_call(['bash',d/'compile.sh','conifer',*[p for k in release_choices for p in [k,k+'_min']]])
 sp.check_call([sys.executable,d/'lexcmp.py',*release_choices])
 for k in release_choices:
  sp.check_call([sys.executable,d/'check.py',k])
  sp.check_call([sys.executable,d/'resident.py',k])
def run(i):
 tags='coniferA coniferR coniferC coniferG'.split()
 arms='nene_min kea_min puffbird_min'.split()+['conifer:'+str(h)for h in range(33)]
 folder=['ascent','arroyo','crater','clearing'][i]
 trial(tags[i],folder,0,arms,1.87,[6619634,9237076,6800973,4220915][i])
 summary(tags[:i+1])
 if i in [1,3]:
  txt=sp.check_output([sys.executable,d/'conifer_results.py',*tags[:i+1]],text=True)
  (d/('conifer%d.txt'%(25*(i+1)))).open('x').write(txt)
  print(txt,flush=True)
if __name__=='__main__':
 for t in sys.argv[1:]:
  if t=='build':build()
  else:run(int(t))
