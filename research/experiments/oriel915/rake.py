from surge import *
def rake(z=None):
 z=z or surge()
 i=z.index('static inline __attribute__((always_inline)) bool fan(')
 j=z.index('// For an attempted exchange',i)
 f=z[i:j]
 z=z[:i]+z[j:]
 f=rep(f,' uint32_t l=junction[u][v]', ' double th=1/invT,', ''' auto l=rake.quote[u][v];
 double base=slack+l.value-rake.quote[u][x].value-rake.quote[y][v].value;
''')
 f=rep(f,'  uint32_t ge=l+junction[y][d]', '  b>>=12;', '''  auto h1=rake.quote[y][d],h2=rake.quote[o][x];
  double coin=coins[b&4095]*th;
  double bonus=(rake.mode&2)?max({l.weak,h1.weak,h2.weak}):0.;
  double z=base+h1.value+h2.value-rake.quote[o][d].value+bonus
    -(s.PO[w]-s.PO[i])*P+(s.PP[w]-s.PP[i])*Q+coin;
  if(z>best){
   best=z;carry=coin;kept=w;
   if(!(rake.mode&8)||z>bonus+rake.base)break;
  }
''')
 f=one(f,' m.dC=(s.PO[k]-s.PO[i])*p-(s.PP[k]-s.PP[i])*q;', ''' uint32_t ge=junction[u][v]+junction[y][k==N?N:s.p[k]]+junction[k?s.p[k-1]:N][x];
 uint32_t old=junction[u][x]+junction[y][v]+junction[k?s.p[k-1]:N][k==N?N:s.p[k]];
 m.dGi=int(ge&524287)-int(old&524287);m.dEi=int(ge>>19)-int(old>>19);
 m.dC=(s.PO[k]-s.PO[i])*p-(s.PP[k]-s.PP[i])*q;''')
 z=one(z,'static void anneal(',inc('rake')+'\n'+f+'static void anneal(')
 z=one(z,' multiK=4;nShift=GAP;', ''' rake.mode=atoi(envs("MODE","0"));rake.n=atoi(envs("WAYS","4"));
 rake.amount=atof(envs("AMOUNT",".67"));rake.extra=atof(envs("EXTRA",".065"));
 rake.start=atof(envs("FROM",".12"));rake.stop=atof(envs("TO",".955"));rake.weight=atoi(envs("WEIGHT","14"));
 multiK=clamp(rake.n,1,5);nShift=GAP;''')
 z=one(z,'   chance=frac<.32?14:frac>.71?14:12;', '''   chance=rake.mode&16?rake.weight:frac<.32?14:frac>.71?14:12;''')
 z=one(z,' if(shortlist){initQ(shortlist);ratesA.refresh();}', ' if(shortlist){initQ(shortlist);ratesA.refresh();rake.update(s,0.);}')
 z=one(z,'    ratesA.refresh();','    ratesA.refresh();rake.update(s,frac);')
 z=one(z,'+(soft?scal*.16*clamp((fraction-.07)*4.,0.,1.):0.),carry)', '+(soft?rake.base:0.),carry)')
 return z
if __name__=='__main__':build('rake',trial(rake()))
