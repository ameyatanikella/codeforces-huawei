from pathlib import Path
from cpu import build
s=Path('../solver_v17.cpp').read_text()
s=s.replace('static LinkHistory recent;', '''static LinkHistory recent;
static int RLEN[505], LLEN[505];
static int how=atoi(envs("HOW","0")), chance=atoi(envs("CH","128")), maxL=atoi(envs("MAXL","14"));
static void borders(const State &s,RNG &rng){
    double val[505];
    for(int i=0;i<N;i++){
        int u=s.p[i],v=s.at(i+1);
        double z=sv(u,v)*s.invQG-.002*rv(u,v);
        if(how==1) z-=BESTV[u];
        if(how==2 && recent.count)z=(recent.next[u][rng.range(recent.count)]==v)?1:0;
        if(how==3)z=0;
        val[i]=z;
    }
    for(int i=0;i<N;i++){
        int x=i,y=i;
        double vx=1e12,vy=1e12;
        for(int j=0;j<maxL;j++){
            double noise=0.00006*j+rng.uni()*.0005;
            if(i+j<N && val[i+j]+noise<vx)vx=val[i+j]+noise,x=i+j;
            if(i-j>0 && val[i-j-1]+noise<vy)vy=val[i-j-1]+noise,y=i-j;
        }
        RLEN[s.p[i]]=x-i+1;
        LLEN[s.p[i]]=i-y+1;
    }
}''').replace('static double BESTV[505];','').replace('static LinkHistory recent;', 'static double BESTV[505];\nstatic LinkHistory recent;')
s=s.replace('int a1 = sd ?', '''if(shortlist&&((r2>>40)&255)<(unsigned)chance)gap=sd?RLEN[s.p[y]]:LLEN[s.p[x]];
        int a1 = sd ?''').replace('refreshBad(s);','''refreshBad(s);
                if(shortlist) borders(s,rng);''')
build(s,'chunks')
