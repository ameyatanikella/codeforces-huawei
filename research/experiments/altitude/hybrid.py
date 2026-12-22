# Compare a fixed rule on untouched data before promoting it. This variant
# uses one common engine. Input span is measured before window propagation.
s=Path('research/sources/former_names/solver_updraft.cpp').read_text()
sub('static void anneal(','''// A longer unconstrained range exposes many more plausible link choices.
// Give the wider schedules more starts and a longer mixing phase.
static bool broad;
static void anneal(''')
sub(' constexpr double launch=.29;', ' const double launch=broad?.15:.29;')
sub(' propagateWindows();',''' ll room=0;
 for(int u=0;u<N;++u)room+=hi[u]-lo[u]+1;
 broad=room>160LL*N;
 propagateWindows();''')
sub(' int cnt=3;',' int cnt=broad?6:3;')
sub('int length=1+min(pass,5);','int length=broad?1:1+min(pass,5);')
sub('b=min(N,i+1+r.range(length))','b=broad?i+1:min(N,i+1+r.range(length))')
