from pathlib import Path
from cpu import build
s=Path('../solver_v17.cpp').read_text().replace('static LinkHistory recent;', '''static LinkHistory recent;
static int PR[505][16],mode=atoi(envs("MODE","0")),ch=atoi(envs("CH","128")),LIM=atoi(envs("LIM","12"));''')
s=s.replace('if (shortlist && recent.count >= 4 && (r1 >> 32) < 1073741824u) {','''int col=-1;
        if (shortlist && recent.count >= 4 && (r1 >> 32) < 1073741824u) {''').replace('recent.next[px][rng.range(recent.count)]','recent.next[px][col=rng.range(recent.count)]')
s=s.replace('recent.save(peak);','''for(int i=0;i<N;i++) PR[peak.p[i]][recent.slot]=peak.at(i-1);
                        recent.save(peak);''')
s=s.replace('int a1 = sd ?', '''if(shortlist&&recent.count>=4&&((r2>>40)&255)<(unsigned)ch&&(mode!=1||col>=0)&&(mode!=2||col<0)){
            if(col<0||mode==3)col=rng.range(recent.count);
            int h=1;
            if(sd){
                while(h<LIM&&y+h<N&&recent.next[s.p[y+h-1]][col]==s.p[y+h])h++;
            }else{
                while(h<LIM&&x>=h&&PR[s.p[x-h+1]][col]==s.p[x-h])h++;
            }
            if(h<LIM)gap=h;
        }
        int a1 = sd ?''')
build(s,'lock')
