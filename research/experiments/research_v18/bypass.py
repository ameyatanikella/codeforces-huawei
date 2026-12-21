from pathlib import Path
from cpu import build
s=Path('../solver_v17.cpp').read_text()
s=s.replace('static LinkHistory recent;', '''static LinkHistory recent;
static int RLEN[505], LLEN[505];
static int chance=atoi(envs("CH","100")), maxL=atoi(envs("MAXL","9")), maskL=atoi(envs("MASK","16383"));
static double award=atof(envs("AW","0.0")),coef=atof(envs("CO","1.0"));
static void borders(const State &s,RNG &rng){
    double cost[505],left[505],right[505];
    auto val=[&](int a,int b){return sv(a,b)*s.invQG-.002*rv(a,b);};
    for(int i=0;i<N;i++){
        int a=s.p[i],b=s.at(i+1);
        cost[i]=coef*val(a,b)+(recent.count && recent.next[a][rng.range(recent.count)]==b?award*.001:0);
        right[i]=left[i]=-1e30;
    }
    for(int i=0;i<N;i++){
        int u=s.at(i-1);
        for(int j=i;j<min(N,i+maxL);j++){
            double e=val(u,s.at(j+1))-.00006*(j-i)+.00055*rng.uni();
            double r=e-cost[j],l=e-(i?cost[i-1]:0);
            if(r>right[i])right[i]=r,RLEN[s.p[i]]=j-i+1;
            if(l>left[j])left[j]=l,LLEN[s.p[j]]=j-i+1;
        }
    }
}''')
s=s.replace('int a1 = sd ?', '''if(shortlist&&((r2>>40)&255)<(unsigned)chance)gap=sd?RLEN[s.p[y]]:LLEN[s.p[x]];
        int a1 = sd ?''').replace('if (shortlist) {\n\t\t\t\t// Each history','''if (shortlist) {
                if(!(iters&maskL)) borders(s,rng);
                // Each history''')
build(s,'bypass')
