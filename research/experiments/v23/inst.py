from pathlib import Path
import sys,random
def files(k,seed):
 r=random.Random(349+seed)
 ds=Path('../research_v20/improvement_holdout_inputs')
 L=[]
 for group in ['hard','fp','tf','dr']:
  p=sorted((ds/group).glob('*.in'));r.shuffle(p)
  L+=p[:k]
 for group in ['bench_shadow','bench_shadow_r5','bench_shadow_holdout'][:(k//7)+1]:
  q=sorted(Path('../research_v20',group).glob('*.in'))
  L+=[x for x in q if int(x.stem.split('N')[-1])>260]
 r.shuffle(L);return L
if __name__=='__main__':print(' '.join(str(p) for p in files(*map(int,sys.argv[1:]))))
