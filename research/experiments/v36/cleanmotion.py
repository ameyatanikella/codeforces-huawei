"""Uninstrumented movement kernels, shared with the exact study implementations."""
exec(open('blue2.py').read())
assert hashlib.sha256(s.encode()).hexdigest()=='88a7f070c22b02307e79d57655c51cb0e4f6a9bca57f2e222dd7113c1e04bbaa'
def movement(feature,config):
    global s
    marker=' if(mainPass&&shortlist)fprintf(stderr,"LOOP ");'
    add(' BADN=0;\n}',marker)
    def execute(stage):
        text=Path(stage+'.py').read_text()
        if stage=='forward':text=text.replace('exec(open("splitbeam.py").read())','')
        else:text=text.replace("exec(open('counter.py').read())",'')
        exec(text,globals())
    if feature=='joint':
        execute('pivot')
        for line in ['  ++calls;','   ++examined;','     ++combos;','     ++admissible;',
          '  if(a.m.b<h&&a.m.j>h)++both;else ++single;','  paid+=a.diff<0;positive+=a.value>0;',
          '  double prev=BEST_F;']:
            rep(line+'\n','')
        rep('more+=BEST_F>prev;','')
        cut(' long long calls=0,examined=', ' static double jitter(')
    elif feature=='row':
        execute('intervals')
        rep('runs=0,connected=0;', 'runs=0;')
        rep('  int run=0;runs=connected=0;', '  runs=0;')
        rep('   if(!id)run=0;else ++runs,connected=max(connected,++run);','   runs+=id!=0;')
        rep('  ++calls;\n','')
        cut('  ++moves;\n  if(connected','  return true;', '  if(!w.total)offerBest(s);\n')
        cut(' long long calls=0,moves=', ' double solve(const State&')
    elif feature=='branch':
        execute('splitbeam')
        execute('forward')
        cut('#ifndef SPLIT_CAP','struct SplitBeam')
        rep('Node q[SPLIT_CAP];','Node q[8];')
        if 'SPLIT_CAP' in s:rep('SPLIT_CAP','8')
        cut(' long long calls=0,opened=', ' struct Node{')
        rep(' long long winners[2]={},miss[2]={};\n','')
        for line in ['  ++opened;','      ++trials;','   ++completed;','  ++calls;']:
            rep(line+'\n','')
        cut('   if(!ok){++miss[forward];','   apply(s,w,best);','   if(!ok)return false;\n')
        rep('++feasible,offerBest(s);','offerBest(s);')
    else:raise ValueError(feature)
    cut(' if(mainPass&&shortlist)fprintf(stderr,',' BADN=0;\n}')
    assert 'fprintf(stderr' not in s and 'SPLIT_CAP' not in s
    filtered=set(re.findall('envs\\("([A-Z0-9_]+)"',s))-{'ROUTE_TL','ROUTE_RNG'}
    assert set(config)<=filtered, (feature,config,filtered)
    frozen(config)
