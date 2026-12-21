from release9 import *
from cpu import cpumany,published
names=['mr101','mr102','mr104']
if __name__=='__main__':
 z=published(names)
 z['mix105']=make('mr105')
 z['mix106']=make('mr106')
 z['mix107']=make('mr107')
 z['mix118']=make('mr118')
 z['mix119']=make('mr119')
 cpumany(z)
