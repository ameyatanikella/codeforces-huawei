from boundary import *
def fence(z):
 z=z.replace('static bool retried;', (d/'fence.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' const double curve=0.11,',' fence.init();\n const double curve=0.11,')
 z=z.replace('purse.reset();mirror(s,win,shortlist);','fence.next=frac;purse.reset();mirror(s,win,shortlist);')
 z=z.replace('    net.save(s,frac);','    net.save(s,frac);fence.update(s,frac,net.p,net.n);')
 z=z.replace('  auto rescue=[&](double bump){', '  auto rescue=[&](double bump){')
 z=z.replace('   d+=relief.add(s,m);','   if(!m.type&&!fence.allowed(s,m))continue;\n   d+=relief.add(s,m);')
 a=z.index('static bool chainStep(');q=z.index('// Track connections',a)
 c=z[a:q].replace('!precedenceBlock(s,h)', '(!(fence.mode&524288)&&!fence.allowed(s,h))||!precedenceBlock(s,h)')
 z=z[:a]+c+z[q:]
 z=z.replace(' const vector<int>&out=', ' fence.show();\n const vector<int>&out=')
 assert z.count('fence.allowed')==3 and 'fence.next=frac' in z and 'fence.update' in z
 return z
if __name__=='__main__':(b/'fence.cpp').write_text(fence(seal(peregrine())))
