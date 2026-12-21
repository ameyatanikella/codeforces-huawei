def mobility(graph=True):
    add('static double rent;',inc('movement_model').rstrip())
    add(' propagateWindows();',' rangeModel.start(M);')
    add('   if(mainPass&&shortlist)net.save(s,frac);','   if(mainPass&&shortlist&&!(iters&16383))rangeModel.sample(s,frac);')
    rep('if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);','if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd)-.24*rangeModel.pulse*rangeModel.strength*frac*(1.-frac);')
    add('    int changes=0;', '''    if(mainPass&&shortlist)target*=exp(-1.72*rangeModel.cool*rangeModel.strength*frac*(1.-frac));''')
    if graph:
        add(' int16_t visits[505][505],arrivals[505][505],last[505][505];',' int16_t initial[505][505];int sumArrival[505][505];')
        add('    arrivals[u][v]+=last[u][v]+1!=n||n==1;', '''    if(!last[u][v])initial[u][v]=n;
    sumArrival[u][v]+=n;''')
        rep('    double x=.68*freq[cnt]+(1.-.68)*hit[arrivals[u][v]];', '''    double a=rangeModel.refresh*rangeModel.strength;
    double f=.68+.24*max(0.,a);
    double x=f*freq[cnt]+(1.-f)*hit[arrivals[u][v]];
    if(cnt){
     x+=2.1*a*(sumArrival[u][v]/double(cnt)/(n+1.)-.5);
     x+=.96*max(0.,a)*((last[u][v]-initial[u][v])/double(n)-.5);
    }''')
        rep('  value+=.52*advice0[u][v];','  value+=(.52+.27*rangeModel.refresh*rangeModel.strength)*advice0[u][v];')
    add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"MOTION %.9g %.9g %.9g %d %.9g\n",rangeModel.staticLevel,rangeModel.adjustedLevel,rangeModel.strength,rangeModel.recorded,rangeModel.total);''')
