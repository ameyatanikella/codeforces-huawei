from pathlib import Path
w=Path('/tmp/routing_direction_940');s=Path('/Users/ameya/Downloads/files/routing/solver_v3_1.cpp').read_text()
s=s.replace('static vector<int> assignment(', 'static vector<double> candidateDual;\nstatic vector<unsigned char> candidateLegal;\nstatic vector<int> assignment(')
s=s.replace('    return p;\n}\n\n// ---------------------------------------------------------------- assignment cycle cover', '    if(n==N+1&&sign<0) candidateDual=v;\n    return p;\n}\n\n// ---------------------------------------------------------------- assignment cycle cover')
s=s.replace('    for (int a = 0; a < N; a++)\n        for (int b = 0; b < N; b++) {\n            if (a == b || isAnc[a][b])', '    candidateLegal.assign(N*N,0);\n    for (int a = 0; a < N; a++)\n        for (int b = 0; b < N; b++) {\n            if (a == b || isAnc[a][b])')
s=s.replace('            w[(size_t)a * n + b] = wEdge(a, b);','            w[(size_t)a * n + b] = wEdge(a, b);\n            candidateLegal[a*N+b]=1;')
start=s.index('static bool propose(')
s=s[:start]+'''static void dualCandidates(int mode) {
    if(candidateDual.size()!=size_t(N+2)||candidateLegal.size()!=size_t(N*N)) return;
    for(int a=0;a<N;++a) {
        vector<int> raw,dual;
        for(int b=0;b<N;++b) if(candidateLegal[a*N+b]) raw.push_back(b);
        dual=raw; int count=min(24,int(raw.size()));
        partial_sort(raw.begin(),raw.begin()+count,raw.end(),[&](int b,int c){return wEdge(a,b)>wEdge(a,c);});
        partial_sort(dual.begin(),dual.begin()+count,dual.end(),[&](int b,int c){return wEdge(a,b)+candidateDual[b+1]>wEdge(a,c)+candidateDual[c+1];});
        raw.resize(count);dual.resize(count);
        if(mode==1) preferred[a]=raw;
        else if(mode==2) preferred[a]=dual;
        else {
            vector<int> merged;
            for(int j=0;j<count&&int(merged.size())<count;++j)for(int v:{dual[j],raw[j]})
                if(int(merged.size())<count&&find(merged.begin(),merged.end(),v)==merged.end())merged.push_back(v);
            preferred[a]=std::move(merged);
        }
    }
}
''' +s[start:]
s=s.replace('        if (mode == "anneal") {','        int cm=atoi(envs("ROUTE_CANDIDATES","0"));if(cm)dualCandidates(cm);\n        if (mode == "anneal") {')
(w/'dual_experiment.cpp').write_text(s)
