"""Couple conditional slot messages to the opportunity cost of the one-to-one matching."""
exec(open('stride37.py').read())
add('// Sparse weighted walks through all N slots.',inc('../v37/residual'))
add(' if(N>=50)walks.prepare(1./QG_EST);',' if(N>=50)atlas.prepare(1./QG_EST);')
# Shrink edge desirability toward the one-to-one assignment sensitivity.
rep('w[i][j]=kernel(sv(i,a)*q-.002*rv(i,a)-toll*tax[i][a]-res[i]-bid[a]);','''double raw=sv(i,a)*q-.002*rv(i,a)-toll*tax[i][a]-res[i]-bid[a];
    w[i][j]=kernel(.67*raw-.33*atlas.regret[i][a]);''')
rep('temp*log(p)-r','(.73*temp*log(p)-.27*atlas.regret[i][j])-r')
cut(' double ranked(int i,int j,bool in){','} atlas;')
cut(' double power=atof(envs("ARCGAIN"', ' double compute(const vector<double>&w', ' double cost=.18;\n')
cut('   if(weightMode==1)', '   regret[i][j]=float(clamp')
cut('   fit[i]=1.e20;', '   for(int j=0;j<n;j++){')
cut('    if(j!=match[i])fit[i]', '  return total;', '   }\n  }\n')
frozen(dict(PLMIX=.76,PLLIVE=1.15,PLTIME=.31,PLTEMP=.126,PLPASS=3))
