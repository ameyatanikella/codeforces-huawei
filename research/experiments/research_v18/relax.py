from pathlib import Path
from cpu import build
s=Path('../solver_v17.cpp').read_text()
s=s.replace('struct WindowPenalty {','''static int sat=atoi(envs("S","4")), cap=atoi(envs("CAP","32")), offsetW=atoi(envs("OFF","0"));
struct WindowPenalty {
    static int shape(int x){return min(sat,x)+(x?offsetW:0);}''').replace('weight[k] * distance(v, k)','weight[k] * shape(distance(v, k))').replace('w * weight[j]','shape(w) * weight[j]').replace('mx > 8','mx > cap').replace('max(u, v) > 8','max(u, v) > cap').replace('weight[a] * u + weight[c] * v','weight[a] * shape(u) + weight[c] * shape(v)')
s=s.replace('double control = 1.0;', '''double control = 1.0;
    double targetD=atof(envs("D","0")), basis=atof(envs("P","1")), expD=atof(envs("E","2"));
    int sumD=0;''').replace('if (iters && !win.total)', 'sumD+=win.total; if (iters && !win.total)').replace('control = clamp(control','''if(targetD){
                        double goal=targetD*pow(1.-u,expD)+.05;
                        control=clamp(control*exp(.04*clamp(log((sumD/128.+.01)/goal),-2.,2.)),.01,30.);
                        sumD=0;
                        }else control = clamp(control''').replace('pressure = scale * .075','pressure = basis * scale * .075')
build(s,'relax')
