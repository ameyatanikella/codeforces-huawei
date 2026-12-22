from pack import pack
import hashlib
assert Path(os.environ['S']).read_bytes()==Path('../v27/release_b.cpp').read_bytes()
rep('Multi-Agent Collaboration Routing v27b.', 'Multi-Agent Collaboration Routing v35b.')
code=Path('project.inc').read_text().replace('sep[506],','')
rep('static State stash',code+'\nstatic State stash')
exec(Path('pfix.py').read_text())
cut('static int projections,paths,records;', 'static bool project')
rep(' ++projections;\n','')
rep(' paths++;\n','')
rep(' ++records;valueP+=(exp(result.F())-exp(BEST_F))*100/U;\n','')
rep('double deadline,double heat=1.0,double mu0=0.0){', 'double deadline,double tail,double heat=1.0,double mu0=0.0){')
rep(' double fraction=0;', ''' // Measure the temperature and window charge reached by this instance.
 // Use those scales for two short searches starting at the best legal route.
 double anchor=0,anchorP=0,local=0;
 int part=-1;
 double fraction=0;''')
rep('   if(t>deadline)break;\n   double frac=(t-start)*invDur;fraction=frac;', '''   if(t>(soft?tail:deadline))break;
   double frac=(t-start)*invDur;
   if(soft&&frac>=stopsoft&&!BEST.p.empty()){
    if(part<0){
     anchor=1/invT;anchorP=pressure;
    }
    // Retain a repair of the outgoing state before the next rollback.
    double begin=start+(deadline-start)*stopsoft;
    double z=2*(t-begin)/(tail-begin);
    local=z-int(z);
    if(int(z)!=part){
     if(win.total)project(s,80,tail);
     closeWindows();
     part=int(z);
     s=BEST;
     soft=true;
     win.init(s);
     feasibleSamples=0;
    }
    frac=stopsoft-.00001;
   }
   fraction=frac;''')
rep('    double u=frac/stopsoft;', '''    if(part>=0&&win.total&&!(iters&16383))project(s,40,tail);
    double u=frac/stopsoft;''')
rep('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(part>=0){
    invT=1/(anchor*2.2*pow(.48/2.2,local));
    pressure=anchorP*(.75+local*local*1.9);
   }''')
rep(' closeWindows();\n offerBest(s);',''' if(part>=0&&win.total)project(s,80,tail+.001);
 closeWindows();
 offerBest(s);''')
rep('anneal(cur,rng,TL*(N<50?.962:cutoff),.7);','anneal(cur,rng,TL*(N<50?.962:cutoff),TL*.956,.7);')
rep('    const double f=.949;', '    const double f=.968;')
Path('../../sources/former_names/solver_v35b.cpp').write_text(s)
Path('../../../versions/compact/v35b.cpp').write_text(pack(s))
