#!/usr/bin/env python3
"""mkbranch.py popx.cpp branch.cpp : one shared hot phase to schedule fraction F0, KD branches from there, then a merging anneal"""
import sys
s=open(sys.argv[1]).read()
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(a[:80],s.count(a));s=s.replace(a,b)
r('static double FR0=0,FREEZE=0;','static double FR0=0,FREEZE=0,FR1=1,ADJ0=0,ADJ1=0;')
r('frac=FR0+(1-FR0)*(t-start)*invDur;','frac=FR0+(FR1-FR0)*(t-start)*invDur;')
r('double invT=1.0/T0,adj=0.0;','double invT=1.0/(T0*pow(Tend/T0,FR0)*exp(ADJ0)),adj=ADJ0;')
r('purse.reset();closeWindows();\n offerBest(s);\n BADN=0;','ADJ1=adj;purse.reset();closeWindows();\n offerBest(s);\n BADN=0;')
r('''     double keepF=FR0;FR0=0;
''','''     double keepF=FR0,f0=atof(envs("F0","0")),hot=atof(envs("HOT","0"))*TL,carry=0;FR0=0;
     if(f0>0){
      FR1=f0;anneal(begin,rng,elapsed()+hot,.7);carry=ADJ1;
      if(mirrored){static WindowPenalty w;fill_n(w.multiplier,N,4);w.init(begin);mirror(begin,w,sl);}
      if(BEST_F>topF)top=BEST,topF=BEST_F;
      slotPrices();edgePrices(1.0/QG_EST);makeCandidates();FR1=1;
      if(begin.cost>B||!validOrder(begin.p))begin=top;
      if(getenv("STAT"))fprintf(stderr,"hot F %.6f adj %.3f t %.3f\\n",begin.F(),carry,elapsed()/TL);
     }
''')
r('State c=begin;anneal(c,rng,elapsed()+dl,.7);','State c=begin;FR0=f0;ADJ0=carry;anneal(c,rng,elapsed()+dl,.7);')
r('clearSearch();FR0=keepF;','clearSearch();FR0=keepF;ADJ0=f0>0?ADJ1:0;')
open(sys.argv[2],'w').write(s)
