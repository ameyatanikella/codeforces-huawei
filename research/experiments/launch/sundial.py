params={'sundial':('.7',0),'meridian':('.45',3)}
coef,passes=params[name]
code=(d/'envelope.inc').read_text().replace('double charge[505][505],old[505][505],strength=.44,blend=.70;', 'double charge[505][505],old[505][505];')
a=code.index('  strength=atof(')
code=code[:a]+code[code.index('  auto p=scheduleBy',a):]
code=code.replace('old[u][v]*(1.-blend)+strength*bill(l)', 'old[u][v]*.30+'+coef+'*bill(l)')
code=code.replace('int repeat=0,updates=0;', 'int updates=0;')
s=s.replace('static void edgePrices(',code+'\nstatic void edgePrices(')
s=s.replace('slotPrices();edgePrices(1.0/QG_EST);','slotPrices();envelope.setup();edgePrices(1.0/QG_EST);')
s=s.replace('float base=a.score+row[i]-a.bill[i];','float base=a.score+row[i]-a.bill[i]-(.55/sc)*envelope.charge[i][k];')
if passes:
 s=s.replace('   if(soft&&dual.mode', '''   if(soft&&envelope.updates<3&&frac>.22+envelope.updates*.28){
    ++envelope.updates;envelope.refresh(s.p);edgePrices(s.invQG);makeCandidates();
    prepareIncoming();initQ(shortlist);
   }
   if(soft&&dual.mode''')
assert 'envelope.setup()' in s and 'envelope.charge[i][k]' in s
