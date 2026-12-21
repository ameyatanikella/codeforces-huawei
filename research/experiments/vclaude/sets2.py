# Third fresh set, made after the vclaude choice was fixed.
import sys;sys.path.insert(0,'research/experiments/vclaude')
from sets import perturbed,generate,root
if __name__=='__main__':generate(perturbed(3391177),202612180001,2,root/'vc_hold2',8)
