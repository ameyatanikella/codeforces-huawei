exec(open('counter.py').read())
add('static double blend=0.253,',inc('growing'))
rep(' double wake=.16;', ''' int16_t initial[505][505],weak[505][505];int mass[505][505];
 double wake=.16+.087*evo.p[4];''')
add('    arrivals[u][v]+=last[u][v]+1!=n||n==1;', '''    if(!last[u][v])initial[u][v]=n;
    weak[u][v]+=k<lo[u]||k>hi[u]||k+1<lo[v]||k+1>hi[v];
    mass[u][v]+=n;''')
rep('  wake=part+.135;', '''  wake=part+.135+.052*evo.p[5];
  const double mix=clamp(.43+.165*evo.p[0]+.125*evo.p[10]*(2*part-1.),.08,.81);
  const double in=clamp(mix+.19*evo.p[3],.045,.94);
  const double residency=.68+.30*evo.p[6];''')
rep('    double x=.68*freq[cnt]+(1.-.68)*hit[arrivals[u][v]];', '''    double x=residency*freq[cnt]+(1.-residency)*hit[arrivals[u][v]];
    if(cnt){
     x+=1.06*evo.p[7]*((last[u][v]-initial[u][v])/double(n)-.5);
     x-=1.45*evo.p[8]*weak[u][v]/(cnt+3.);
     x+=2.1*evo.p[9]*(double(mass[u][v])/cnt/(n+1.)-.5);
    }''')
rep('  value+=.52*advice0[u][v];','  value+=(.52+.32*evo.p[1])*advice0[u][v];')
rep('    double used=1.72*','    double used=(1.72+1.35*evo.p[2])*')
rep('    double q=(1.-.43)*((weight[u][v]-alpha*bid[v])*(5./unit))+.43*x-used;', '    double q=(1.-mix)*((weight[u][v]-alpha*bid[v])*(5./unit))+mix*x-used;')
rep('    double y=(1.-.43)*((weight[u][v]-alpha*res[u])*(5./unit))+.43*x-used;', '    double y=(1.-in)*((weight[u][v]-alpha*res[u])*(5./unit))+in*x-used;')
rep('    if(ema<0)ema=ratio;', '''    if(mainPass&&shortlist){
     if(!(iters&16383))evo.update(s,frac);
     ratio*=evo.corr;
    }
    if(ema<0)ema=ratio;''')
rep('    int changes=0;','    if(mainPass&&shortlist)target*=evo.schedule(frac);\n    int changes=0;')
rep('CH=0.059,','CH=0.059*exp(.83*evo.p[17]),')
rep('pressure=scale*.075*.25*control*pow(2.0/.075,u*u);','pressure=scale*.075*.25*control*pow(2.0/.075,u*u+.42*evo.p[18]*u*(1.-u));')
rep('initprice=0.71,pEnd=0.747;', 'initprice=.71+.37*evo.p[19],pEnd=.747+.176*evo.p[21];')
rep('price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);','price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd)+.19*evo.p[20]*frac*(1.-frac);')
rep('pivot=0.048;', 'pivot=.048+.038*evo.p[22];')
rep('const double lose=2.52;', 'const double lose=2.52*exp(.27*evo.p[23]);')
rep('const int chance=8, GRate=256;', 'const int chance=8+int(round(3*evo.p[24])), GRate=256;')
rep('origin=0.469;', 'origin=.469+.106*evo.p[25];')
rep('static double blend=0.253,alive=1.29,valuePrice=1.16;', 'static double blend=.253+.184*evo.p[26],alive=1.29+.70*evo.p[27],valuePrice=1.16+.50*evo.p[28];')
rep('double cutoff=0.788;','double cutoff=.788+.052*evo.p[29];')
rep('double start=0.283,next=start;','double start=.283+.184*evo.p[30],next=start;')
rep(' int width=244,degree=15,span=112,',' int width=int(round(244*exp(.45*evo.p[31]))),degree=15,span=112,')
