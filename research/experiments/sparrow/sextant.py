from aim import *
def sextant(z):
 inc=(d/'sextant.inc').read_text().replace(r'\\n',r'\n')
 z=z.replace('static void edgePrices(double t){',inc+'\nstatic void edgePrices(double t){')
 z=z.replace(' toll=.15;slotPrices();edgePrices(1.0/QG_EST);',' toll=.15;slotPrices();edgePrices(1.0/QG_EST);sextant.run(1./QG_EST);')
 z=z.replace('    purse.reset();edgePrices(s.invQG);alternatives(s);', '''    purse.reset();edgePrices(s.invQG);alternatives(s);
     if((sextant.mode&8192)&&deadline-elapsed()>.45)sextant.run(s.invQG);
     ''')
 z=z.replace(' alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();',''' alternatives(s);
 if((sextant.mode&16384)&&!(sextant.mode&1))sextant.run(s.invQG);
 makeCandidates();initQ(shortlist);prepareIncoming();''')
 z=z.replace('   swap(tax[i][j],tax[j][i]);','   swap(tax[i][j],tax[j][i]);swap(sextant.loss[i][j],sextant.loss[j][i]);')
 z=z.replace('   return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];','   return sextant.key(a,x,weight[a][x]-alpha*bid[x])>sextant.key(a,y,weight[a][y]-alpha*bid[y]);')
 z=z.replace('   double x=weight[u][v]-alpha*res[u];int t=', '   double x=sextant.key(u,v,weight[u][v]-alpha*res[u]);int t=')
 z=z.replace('  int k=count++;\n  while(k&&key[k-1]<value){','''  if(sextant.mode&65536)value-=(sextant.mode&131072?3.8:1.56)*sextant.loss[u][v]*r;
  int k=count++;
  while(k&&key[k-1]<value){''')
 z=z.replace('  if(z<low)g=k,low=z;', '''  if(sextant.mode&262144)z-=.47*sextant.loss[x][y];
  if(z<low)g=k,low=z;''')
 z=z.replace('     double q=res[x]+bid[y];\n     uint32_t e=junction[x][y];','''     double q=res[x]+bid[y];
     if(sextant.mode&524288){
      uint32_t e=junction[x][y];double true0=(e&524287)*.001*s.invQG-(e>>19)*.000002;
      q+=.52*(true0+sextant.loss[x][y]-q);
     }
     uint32_t e=junction[x][y];''')
 z=z.replace('   return res[u]+bid[v]-(e&524287)*slope+(e>>19)*.000002;', '''   double raw=res[u]+bid[v]-(e&524287)*slope+(e>>19)*.000002;
   if(sextant.mode&1048576)raw+=.65*(sextant.loss[u][v]-raw);
   return raw;''')
 z=z.replace('purse.reset();closeWindows();','sextant.show();purse.reset();closeWindows();')
 for t in ['65536','262144','1048576','524288','8192','16384']:assert 'sextant.mode&'+t in z,t
 assert z.count('sextant.run(')==3 and z.count('sextant.key(')==3
 return z
if __name__=='__main__':(b/'sextant.cpp').write_text(sextant(direct(linnet(),7)))
