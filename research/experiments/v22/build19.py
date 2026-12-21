from pathlib import Path
exec(Path('build18.py').read_text().split('\nPath("lab.cpp")')[0])
aux=Path('upper.inc').read_text().split('static double bound')[0]
aux='static int owner[505];\n'+aux.replace(' double sum=0;', ' for(int j=1;j<=n;j++)owner[j-1]=p[j]-1;\n double sum=0;')
rep('static void edgePrices(',aux+Path('sensitivity.inc').read_text()+'\nstatic void edgePrices(')
rep(' makeCandidates();',''' strength=atof(envs("STRENGTH",".75"));feedback=atof(envs("FD",".12"));stretch=atof(envs("ST","1"));wt=atof(envs("COST",".33"));
 if(strength||feedback)sensitivity();
 makeCandidates();''')
rep('  double value=join-tax2','  double value=join-feedback*alt[u][v]-tax2')
s=s.replace('envs("TOLL",".55")','envs("TOLL",".45")').replace('envs("TAX","0")','envs("TAX",".07")').replace('envs("FEE",".95")','envs("FEE",".6")')
Path('lab.cpp').write_text(s)
