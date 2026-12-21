from pathlib import Path
import re
exec(open('b10.py').read().rsplit('put()',1)[0])
cut(' double when=atof',' const double lose=2.4;', ' bool refreshed=false;\n')
cut('    if(mainPass&&frac>when){','    if((iters&8191)==0)updateCoalitions(s,rng);','''    // Re-estimate the quality slope once a good order exists.
    // The regional penalty selects outgoing candidates only.
    if(mainPass&&!refreshed&&frac>.34){
     refreshed=true;
     edgePrices(1./max(1.,s.G+Qsum));
     regions(s,.17*scal,.17*scal);
     makeCandidates();
     for(int u=0;u<N;u++){rerank(s,u);fillQ(u,shortlist);}
    }
''')
rep('Routing v27b.', 'Routing v33c.')
pre('static void regions(const State&s,double temp,double rate){','''// Insertion at gap k has variable bill PIN[u]*PO[k]-O[u]*PP[k]
// up to a constant independent of k. This is a heuristic landscape
// for the current order. The exact move delta remains unchanged.''')
rep(' for(int u=0;u<N;u++)for(int v=0;v<u;v++){\n  double joint=0.;',''' // Inner products of square-root probabilities are in [0,1].
 for(int u=0;u<N;u++)for(int v=0;v<u;v++){
  double joint=0.;''')
put('releaseC.cpp')
exec(Path('fit.py').read_text().replace('compact.cpp','compactC.cpp'))
