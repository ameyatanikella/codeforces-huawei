from pathlib import Path
from cpu import build
s=Path('../solver_v17.cpp').read_text()
s=s.replace('static LinkHistory recent;', '''static LinkHistory recent;
static int RLEN[505], LLEN[505];
static int how=atoi(envs("HOW","0")), chance=atoi(envs("CH","128")), maxL=atoi(envs("MAXL","18")), clockM=atoi(envs("STEP","8192"))-1;
static void borders(const State &s,RNG &rng){
    int slot=rng.range(recent.count),j=0;
    for(int i=0;i<N;i++){
        int u=s.p[i],v=s.at(i+1);
        if(i==N-1||recent.next[u][how==1?rng.range(recent.count):slot]!=v || (how==2&&rng.range(12)==0)){
            for(int k=j;k<=i;k++){
                RLEN[s.p[k]]=i-k+1;
                LLEN[s.p[k]]=k-j+1;
            }
            j=i+1;
        }
    }
}''')
s=s.replace('int a1 = sd ?', '''int g=sd?RLEN[s.p[y]]:LLEN[s.p[x]];
        if(shortlist&&((r2>>40)&255)<(unsigned)chance && g>0 && g<=maxL)gap=g;
        int a1 = sd ?''').replace('if (shortlist) {\n\t\t\t\t// Each history','''if (shortlist) {
                if(recent.count>=4 && !(iters&clockM)) borders(s,rng);
                // Each history''')
build(s,'runs')
