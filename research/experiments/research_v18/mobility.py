from pathlib import Path
from cpu import build
s=Path('../solver_v17.cpp').read_text().replace('double control = 1.0;', '''double control = 1.0;
    int lastNext[505]={};
    double startM=atof(envs("M",".54")), endM=atof(envs("F",".03")), power=atof(envs("P","1.0")), blend=atof(envs("W","1"));
    int mask=atoi(envs("MASK","32767"));''')
a=s.index('double step = clamp(0.055')
b=s.index('last = accepted;',a)
s=s[:a]+'''double step = clamp(0.055 * log(target / (rate + 1e-5)), -0.06, 0.06);
                if(mainPass && shortlist){
                    step *= 1-blend;
                    if(!(iters&mask)){
                        int changed=0;
                        for(int j=0;j<N;j++){
                            int u=s.p[j],v=s.at(j+1);
                            changed+=lastNext[u]!=v;
                            lastNext[u]=v;
                        }
                        double goal=startM*pow(endM/startM,pow(frac,power));
                        step+=blend*clamp(.085*log((goal*N+.5)/(changed+.5)),-.10,.10);
                    }
                }
                adj = clamp(adj + step, -1.8, 1.0);
                '''+s[b:]
build(s,'mob')
