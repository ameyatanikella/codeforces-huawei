from pathlib import Path
from cpu import build
exec(Path('runs.py').read_text().split("build(s,'runs')")[0])
s=s.replace('double control = 1.0;', '''double control = 1.0;
    double targetD=atof(envs("D","0")), riskBias=atof(envs("R","0")), risk=0, factor=atof(envs("F","1"));
    int sumD=0;''').replace('if (iters && !win.total)', 'sumD+=win.total; if (iters && !win.total)').replace('control = clamp(control','''if(targetD){
                        double goal=targetD*(1.-u)*(1.-u)+.05;
                        control=clamp(control*exp(.04*clamp(log((sumD/128.+.01)/goal),-2.,2.)),.01,30.);
                        sumD=0;
                        }else control = clamp(control''').replace('double u = frac / 0.85;', '''risk=riskBias*max(0.,1.-frac*1.4)*2e-6;
                double u = frac / 0.85;''').replace('double d = deltaF(s, m, 1, price);','double d = deltaF(s, m, 1, price)-risk*m.dEi;').replace('? 0.03 : 0.01','? 0.03*factor : 0.01')
build(s,'combo')
