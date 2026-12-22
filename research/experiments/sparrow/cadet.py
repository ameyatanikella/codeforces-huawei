"""Custom invocation only. Compare actual Dunlin search capacity under
three public synthetic profiles. No contest test data are read."""
from workshop import *
from throughput import timed
def raw():
 z=timed(dunlin(),'cadet')
 z=z.replace('purse.reset();closeWindows();','purse.reset();iterations=iters;accepted0=accepted;closeWindows();')
 z=z.replace('tide.record(s);++accepted;if(!win.total)offerBest(s);','tide.record(s);++accepted;++win0;if(!win.total)offerBest(s);')
 for mark in ['iterations=iters','++tries0','++win0','modeCF=1;','CPU_BUDGET=getenv']:
  assert z.count(mark)==1,(mark,z.count(mark))
 assert ' readAll();' not in z
 return z
if __name__=='__main__':
 z=raw()
 print(len(z))
 save('cadet',z)
