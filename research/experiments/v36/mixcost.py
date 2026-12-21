exec(open("forkrule.py").read())
def forkdefaults():
 for k in {'SCUT':'.69','SMAX':'.92','SDEAD':'.38','RATE':'.11','PAY':'.12','EXTRAC':'.14'}.items():
  a,b=k
  q=re.findall(r'envs\("'+a+r'","[^"]+"\)',s)
  assert len(q)==1
  rep(q[0],'envs("'+a+'","'+b+'")')
forkdefaults()
