from build import *
s=(d/'halo.cpp').read_text()
def lane(count,width,gate):
 return s.replace('offset==0||offset>1500',gate).replace('j>=0&&y->count<stopAt;j--','j>=max(0,r-'+str(count)+')&&y->count<stopAt;j--').replace('delta<=6&&','delta<='+str(width)+'&&').replace('y->count+65','y->count+145')
v={'corridor':lane(1,16,'offset==0||offset>1500'),'stepover':lane(1,11,'true'),'terrace':lane(9,7,'offset==0||offset>1500')}
compile_cases(v,sys.argv[1:])
