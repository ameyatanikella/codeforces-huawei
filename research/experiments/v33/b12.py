exec(open('base.py').read())
pre('static void slotPrices(){',Path('fusion.inc').read_text())
rep(' toll=.15;slotPrices();edgePrices(1.0/QG_EST);',''' toll=.15;slotPrices();jointPrice();
 double mix=atof(envs("MIX","1")),strength=atof(envs("PEN",".25"));
 for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(tax[i][j]<1e4)
 tax[i][j]=(1-mix)*tax[i][j]+strength/.15*fuse[i][j];
 edgePrices(1.0/QG_EST);''')
put()
