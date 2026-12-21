from pathlib import Path
w=Path('/tmp/routing_direction_940');s=(w/'dual_experiment.cpp').read_text().replace('static vector<double> candidateDual;','static vector<double> candidateDual,verifyU;').replace('if(n==N+1&&sign<0) candidateDual=v;','if(n==N+1&&sign<0){candidateDual=v;verifyU=u;}')
(w/'dual_verify_source.cpp').write_text(s)
