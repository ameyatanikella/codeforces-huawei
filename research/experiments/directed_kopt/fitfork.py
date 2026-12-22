from twins import *
def fit():
 cc('fitfork')
 out=k/'forkmodels.txt';assert not out.exists()
 fns=[p for tag in ['forktrain','forkhold'] for p in sorted((g/tag).glob('*_lktwins.log'))]
 assert len(fns)==50
 sp.run([g/'fitfork',out,*fns],check=True)
if __name__=='__main__':collect();fit()
