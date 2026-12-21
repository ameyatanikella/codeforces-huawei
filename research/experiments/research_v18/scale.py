from pathlib import Path
from cpu import build
exec(Path('runs.py').read_text().split("build(s,'runs')")[0])
s=s.replace('static int how=', '''static int interval=atoi(envs("G","12")), recentMask=atoi(envs("H","131072"))-1;
static int how=''').replace('(how==2&&rng.range(12)==0)','(interval>0 && rng.range(interval)==0)').replace('if(i==N-1||recent.next','if(i==N-1||(how!=3 && recent.next').replace('slot]!=v ||','slot]!=v) ||').replace('(iters & 131071)','(iters & recentMask)')
build(s,'scale')
