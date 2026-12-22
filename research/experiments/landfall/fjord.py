from build import *
eddy=Path('research/sources/former_names/solver_eddy.cpp').read_text()
rime=Path('research/sources/former_names/solver_rime.cpp').read_text()
pivot='   int diff=win.delta(s,m,old,reject);'
end='   if(!(m.type==2?fourPrec'
def combine(s):
 p=s.index(pivot);q=s.index(end,p)
 return s[:p]+eddy[eddy.index(pivot):eddy.index(end,eddy.index(pivot))]+s[q:]
save('fjord',combine(rime))
save('fjordproof',combine(Path('bin/stride/rimeproof.cpp').read_text()))
