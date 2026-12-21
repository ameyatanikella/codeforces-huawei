from boundary import *
def hop(z):
 z=z.replace('static Trellis net;', 'static Trellis net;\n'+(d/'hop.inc').read_text())
 z=z.replace(' const double curve=0.11,',' hop.init();\n const double curve=0.11,')
 z=z.replace('    net.solve(b,deadline,', '    hop.solve(b,deadline,')
 z=z.replace('if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));','if(net.n)hop.solve(cur,min(TL*.945,tm+TL*0.05),0);')
 z=z.replace(' const vector<int>&out=', ' hop.show();\n const vector<int>&out=')
 assert 'hop.solve(b,' in z and 'hop.solve(cur' in z
 return z
if __name__=='__main__':(b/'hop.cpp').write_text(hop(seal(goshawk())))
