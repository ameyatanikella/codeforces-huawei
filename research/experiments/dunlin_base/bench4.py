from lab import *
if __name__=='__main__':
 for n in ['shadowsafe','tailtest']:
  print(n,flush=True)
  q=sp.run([sys.executable,'-u',f/(n+'.py')])
  print('exit',q.returncode,flush=True)
