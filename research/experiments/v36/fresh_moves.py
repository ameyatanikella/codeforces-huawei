"""Keep ordinary scoring, clocks and move logic. Strip only development measurements."""
exec(open('blue2.py').read())
assert hashlib.sha256(s.encode()).hexdigest()=='88a7f070c22b02307e79d57655c51cb0e4f6a9bca57f2e222dd7113c1e04bbaa'
def new_moves(feature,config=None):
    global s
    if feature in ('foldback','attachslots'):
        marker=' if(mainPass&&shortlist)fprintf(stderr,"LOOP ");'
        add(' BADN=0;\n}',marker)
        exec(Path(feature+'.py').read_text().replace("exec(open('studyc.py').read())",''),globals())
        cut(' if(mainPass&&shortlist)fprintf(stderr,',' BADN=0;\n}')
        if feature=='foldback':
            cut(' long long calls=0,changed=', ' static double noise(')
            cut('  ++calls;\n  bool rev=direction', '  bool rev=direction')
            cut('  double before=BEST_F;\n  apply(s,w,pick);', '  return true;', '  apply(s,w,pick);if(!w.total)offerBest(s);\n')
            rep('groups=0,taken=0,penalty=0','groups=0,penalty=0')
            rep('  ans.taken=best;\n','')
        else:
            cut(' long long calls=0,built=',' static double jitter(')
            rep('  ++calls;int count=min(M,','  int count=min(M,')
            rep('  ++built;\n','')
            cut('  double best=BEST_F;\n  apply(s,w,ans);','  return true;','  apply(s,w,ans);if(!w.total)offerBest(s);\n')
            rep('moved=0,reverse=0,diff=0','moved=0,diff=0')
            rep('ans.reverse+=!!(mask>>(k+1));','')
    elif feature=='related':
        exec(open('related_recipe.py').read(),globals())
        couple()
    elif feature=='guide':
        exec(open('guided.py').read(),globals())
        guidance(False)
    else:raise ValueError('Unknown movement '+feature)
    assert 'fprintf(stderr' not in s
    keys=set(re.findall(r'envs\("([A-Z0-9_]+)"',s))-{'ROUTE_TL','ROUTE_RNG'}
    if config is None:config={}
    assert set(config)<=keys,(feature,config,keys)
    frozen(config)
