from build import *
def vacancy(z,mode=None,probe=False):
 s=(D/'vacancy.inc').read_text()
 # Charge relative to the initial anchor, compensating for a substituted
 # block before the anchor as well as before the new gap.
 s=s.replace('(x<y?oy-o:0)','((x<y)-(x<x0))*(oy-o)+(y<x0)*(oy-o)').replace('(x<y?py-p:0)','((x<y)-(x<x0))*(py-p)+(y<x0)*(py-p)')
 if probe:
  s='static int calls[20],wins[20];\n'+s
  s=s.replace('history[n]=x;', '++calls[n];history[n]=x;')
  s=s.replace('    applyMove(s,m);', '    ++wins[n];applyMove(s,m);')
  i=s.index('static bool vacancy(')
  s=s.replace('static bool vacancy(', 'static bool attempt0(')+r'''
static bool vacancy(State&s,WindowPenalty&w,RNG&r,double temp,double price,double pressure){
 ll oc=s.cost,og=s.Gi,oe=s.Ei;int d=w.total;
 bool ok=attempt0(s,w,r,temp,price,pressure);
 if(!ok&&(oc!=s.cost||og!=s.Gi||oe!=s.Ei||d!=w.total))abort();
 if(ok||!(calls[0]&127)){
  ll gg,ee;fullGEi(s.p,gg,ee);
  if(s.cost!=fullCost(s.p)||s.cost>B||gg!=s.Gi||ee!=s.Ei)abort();
  int debt=0;ll x=0,y=0;
  for(int k=0;k<N;k++){
   int v=s.p[k];if(s.pos[v]!=k||s.PO[k]!=x||s.PP[k]!=y)abort();
   for(int t:pred[v])if(s.pos[t]>=k)abort();
   if(w.distance(v,k)>8)abort();
   if(!w.freeAll)debt+=w.distance(v,k)*w.multiplier[v];
   if(w.total&&w.prefix[k+1]!=debt)abort();
   x+=O[v];y+=PIN[v];
  }
  if(debt!=w.total)abort();
 }
 return ok;
}
'''
  z=replace(z,' fputs(buf.c_str(),stdout);', r''' for(int i=0;i<10;i++)fprintf(stderr,"%d %d\n",calls[i],wins[i]);
 fputs(buf.c_str(),stdout);''')
 z=replace(z,'struct Filter{',s+'\nstruct Filter{')
 z=replace(z,' if(shortlist)initQ(shortlist);',''' if(shortlist)initQ(shortlist);
 vacMode=POLICY;vacRate=(vacMode&64)?15:(vacMode&128)?127:47;'''.replace('POLICY',str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))'))
 z=replace(z,'  extension=recovery/invT;\n  Move m;', '''  extension=recovery/invT;
  if(soft&&fraction>((vacMode&256)?.23:.43)&&!(iters&vacRate)){
   if(vacancy(s,win,rng,1./invT,price,pressure)){
    ++accepted;tide.record(s);if(!win.total)offerBest(s);
   }
  }
  Move m;''')
 return z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
if __name__=='__main__':
 progs={'vacancy':vacancy(kagu()),'vacAud':vacancy(kagu(),None,True)}
 if len(sys.argv)>1:many(progs)
 else:print({k:len(v)for k,v in progs.items()})
