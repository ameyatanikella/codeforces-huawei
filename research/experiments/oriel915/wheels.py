from surge import *
from wheel import wheel,returning
from concurrent.futures import ThreadPoolExecutor
if __name__=='__main__':
 def f(arg):
  name,func=arg
  build(name,trial(func(surge())))
 with ThreadPoolExecutor(2) as pool:list(pool.map(f,[('spin',wheel),('lap',returning)]))
