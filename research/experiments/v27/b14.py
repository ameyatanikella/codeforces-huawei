from pathlib import Path
exec(open("base.py").read())
s=Path('release.cpp').read_text()
pre('static void slotPrices(){',Path('joint.inc').read_text())
rep(' toll=.15;slotPrices();edgePrices(1.0/QG_EST);',''' toll=.15;slotPrices();
 commonPrefix();
 double charge=atof(envs("JS","1")),share=atof(envs("SH",".3"));
 for(int u=0;u<N;u++)for(int v=0;v<N;v++)
  tax[u][v]=share*tax[u][v]+charge*common[u][v]*INV_B;
 edgePrices(1.0/QG_EST);''')
pre(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr,"%ld/%ld",accepted,iters);')
put("lab.cpp")
