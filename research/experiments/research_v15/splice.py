from pathlib import Path as P
s=P('crossover.cpp').read_text()
s=s.replace('void cross(',P('splice.inc').read_text()+'\nvoid cross(')
s=s.replace('long long full=','Audit audit;long long full=').replace('total++;','total++;audit.patch(perm,base);')
s=s.replace("<<best<<'\\n';","<<best<<','<<audit.covers<<','<<audit.cuts<<','<<audit.windows<<','<<audit.legal<<','<<audit.wins<<','<<max(best,audit.high)<<'\\n';")
s=s.replace('for(bool slot:{false,true})','for(bool slot:{false})')
P('splice.cpp').write_text(s)
