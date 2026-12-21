from pathlib import Path
from cpu import build
s=Path('runs.py').read_text().split("build(s,'runs')")[0]
exec(s)
s=s.replace('static int RLEN','''static int DIFF[505], ND=0, SLOT=0;
static unsigned QD=atoi(envs("Q","50"));
static int MODE=atoi(envs("MODE","0"));
static int RLEN''').replace('int slot=rng.range(recent.count),j=0;', '''int slot=rng.range(recent.count),j=0;
    SLOT=slot;
    ND=0;''').replace('if(i==N-1||recent.next','''if(recent.next[u][slot]!=v) DIFF[ND++]=u;
        if(i==N-1||recent.next''')
s=s.replace('const int px = s.p[x];','''bool go=shortlist&&ND&&((b1>>8)&255)<QD;
        if(go)x=s.pos[DIFF[rng.range(ND)]];
        const int px = s.p[x];''').replace('if (shortlist && recent.count >= 4 && (r1 >> 32) < 1073741824u) {','''if(go && MODE==1){
            int v=recent.next[px][SLOT];if(v<0)return false;
            y=s.pos[v];
        }else if (shortlist && recent.count >= 4 && (r1 >> 32) < 1073741824u) {''').replace('if(shortlist&&((r2>>40)&255)<(unsigned)chance && g>0 && g<=maxL)gap=g;', '''if(shortlist&&((r2>>40)&255)<(unsigned)chance && g>0 && g<=maxL)gap=g;''')
build(s,'focus')
