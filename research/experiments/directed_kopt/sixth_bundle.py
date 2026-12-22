from group_moves import *
sys.path.insert(0,str(k))
import circuit,corridorfill,pivotal
def choices():
 return {'pathlk63':pivotal.build(529),'pathlk64':corridorfill.build(2),'pathlk65':circuit.build(8)}
if __name__=='__main__':
 for name in ['validate_fill','validate_circuit']:
  s=(j/(name+'.log')).read_text()
  assert 'Traceback' not in s and ('checked' in s or 'verified' in s)
 x=choices()
 check(x);print(commit(x))
