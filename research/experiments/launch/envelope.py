t=tag
tag='plainboth'
exec((d/'forecast.py').read_text())
tag=t
s=s.replace('envs("DIR","2")','envs("DIR","1")')
s=s.replace('static void edgePrices(', (d/'envelope.inc').read_text()+'\nstatic void edgePrices(')
s=s.replace('slotPrices();edgePrices(1.0/QG_EST);','slotPrices();envelope.setup();edgePrices(1.0/QG_EST);')
s=s.replace('  double sc=.001+38./QG_EST;','  double sc=.001+38./QG_EST;\n  double impulse=atof(envs("IMPULSE",".55"))/sc;')
s=s.replace('float base=a.score+row[i]-a.bill[i];','float base=a.score+row[i]-a.bill[i]-impulse*envelope.charge[i][k];')
s=s.replace('   if(soft&&dual.mode', '''   if(soft&&envelope.updates<envelope.repeat&&frac>.22+envelope.updates*.56/max(1,envelope.repeat-1)){
    ++envelope.updates;envelope.refresh(s.p);edgePrices(s.invQG);makeCandidates();
    prepareIncoming();initQ(shortlist);
   }
   if(soft&&dual.mode''')
