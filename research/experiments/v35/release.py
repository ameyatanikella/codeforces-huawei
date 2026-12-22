from pack import pack
import hashlib
base_src=Path(os.environ['S'])
assert hashlib.sha256(base_src.read_bytes()).digest()==hashlib.sha256(Path('../v27/release_b.cpp').read_bytes()).digest()
rep('Multi-Agent Collaboration Routing v27b.', 'Multi-Agent Collaboration Routing v35.')
rep('static State stash',Path('project.inc').read_text().replace('sep[506],','')+'\nstatic State stash')
exec(Path('pfix.py').read_text())
cut('static int projections,paths,records;', 'static bool project')
rep(' ++projections;\n','')
rep(' paths++;\n','')
rep(' ++records;valueP+=(exp(result.F())-exp(BEST_F))*100/U;\n','')
rep(' double fraction=0;', ''' // Four cycles give the late search repeated chances to leave a basin.
 // Preserve the incumbent, history, and fast candidate tables. Only the
 // current order and its window state roll back between cycles.
 const double when=.63,amp=1.4;
 const int pulses=4;
 double pulse=.5;
 int epoch=-1;
 double fraction=0;''')
rep('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   if(soft&&frac>when&&frac<stopsoft){
    double f=(frac-when)*pulses/(stopsoft-when);
    pulse=f-int(f);
    if(int(f)!=epoch){
     if(epoch>=0&&!BEST.p.empty()){
      s=BEST;
      win.total=0;
      win.init(s);
      feasibleSamples=0;
      for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1);
     }
     epoch=int(f);
    }
   }else pulse=.5;''')
rep('    double u=frac/stopsoft;', '''    // A repaired route can improve BEST even if the ongoing search
    // has not returned to feasibility. Continue from the live order.
    if(frac>.48&&win.total&&!(iters&16383))project(s,36,deadline);
    double u=frac/stopsoft;''')
rep('    adj=clamp(adj+step,-1.8,1.0);','''    // Dampen feedback during a cycle so it cannot cancel the reheat.
    adj=clamp(adj+(epoch<0?step:step*.14),-1.8,1.0);''')
rep('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   double burst=epoch<0?0:amp*(.4-pulse);
   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj+burst));''')
Path('../../sources/former_names/solver_v35.cpp').write_text(s)
Path('../../../versions/compact/v35.cpp').write_text(pack(s))
