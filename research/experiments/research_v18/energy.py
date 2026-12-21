from pathlib import Path
from cpu import build
s=Path('../solver_v18.cpp').read_text()
a=s.index('static void anneal(');b=s.index('static void polish(',a)
z=s[a:b].replace('fastAccept(', 'acceptE(').replace('double control = 1.0;', '''double control = 1.0;
    double q=atof(envs("K","0.04"));
    auto acceptE=[&](double z){
        double v=clamp(z,-32.,0.);
        return fastAccept(z+q*v*v/(1+abs(q)*(-v)));
    };''')
s=s[:a]+z+s[b:]
build(s,'energy')
