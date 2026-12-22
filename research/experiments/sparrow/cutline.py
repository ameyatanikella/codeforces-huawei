from workshop import *
def make(z):
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 sub('static void anneal(',(d/'cutline.inc').read_text()+'\nstatic void anneal(')
 sub('  extension=recovery/invT;','''  if(mainPass&&fraction>=.65&&shortlist)cutline.logstep(s,win.total,accepted);
  extension=recovery/invT;''')
 sub(' const vector<int>&out=',' cutline.solve();\n const vector<int>&out=')
 return z
if __name__=='__main__':save('cutline',safe(make(dunlin())))
