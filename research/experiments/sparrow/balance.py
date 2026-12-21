from hawk import *
def balance(z):
 z=z.replace('static void anneal(', (d/'balance.inc').read_text()+'\nstatic void anneal(')
 z=z.replace(' const double curve=0.11',' balance.init();\n const double curve=0.11')
 z=z.replace('    reflect+=.25;','    reflect+=.25;balance.stale=balance.epoch;')
 z=z.replace('    if(m.type||fraction<pivot)return;','''    if(m.type||fraction<pivot)return;
    if(balance.tryOne(s,win,m,d,coin,price,pressure,fraction)){++accepted;return;}''')
 z=z.replace(' purse.reset();closeWindows();',' balance.report();purse.reset();closeWindows();')
 assert 'balance.tryOne' in z and 'balance.stale' in z
 return z
if __name__=='__main__':(b/'balance.cpp').write_text(balance(hawk()))
