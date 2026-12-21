from kestrel import *
def twin(z):
 z=z.replace('struct Purse{',(d/'twin.inc').read_text()+'\nstruct Purse{')
 z=z.replace(' const double curve=0.11,',' twin.init();\n const double curve=0.11,')
 z=z.replace('    high=-1e20;', '    high=-1e20;twin.flip();')
 z=z.replace('    adj=clamp(adj+step,-1.8,1.0);','    if(!twin.active||twin.mode&262144)adj=clamp(adj+step,-1.8,1.0);')
 z=z.replace('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&twin.advance(s,hist,win,frac,pressure,price,iters,rng,1./invT)){
    if(twin.mode&524288)high=-1e20;
    if(!win.total)offerBest(s);
    for(int k=0;k<N;k++){int u=s.p[k];flow.place[u]=k;flow.prev[u]=k+1<N?s.p[k+1]:N;}
   }
   if(twin.active)invT/=twin.factor;''')
 z=z.replace(' purse.reset();closeWindows();',' twin.show();purse.reset();closeWindows();')
 assert 'twin.advance' in z and 'twin.flip' in z
 return z
if __name__=='__main__':(b/'twin.cpp').write_text(twin(kestrel()))
