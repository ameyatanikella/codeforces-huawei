from lab import *
if __name__=='__main__':
 for name in ['shadow','counter','freshpanels']:
  sp.check_call([sys.executable,'-u',f/(name+'.py')])
