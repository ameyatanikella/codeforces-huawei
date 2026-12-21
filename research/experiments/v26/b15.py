exec(open('b13.py').read().rsplit('put("lab.cpp")',1)[0])
pre('static int nextK,stepK;', '''static int inner,nt;''')
pre(' const int liftR=5;', ''' inner=atoi(envs("DK","3"));nt=atoi(envs("DT","18"));
 const double smoothStart=atof(envs("SM",".28"));''')
s=s.replace('prevDepth=fraction>=origin?layers:0;', 'prevDepth=fraction<origin?0:smoothStart?min(layers,1+int(layers*(fraction-origin)/smoothStart)):layers;')
rep('  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],stepK);','''  bool top=depth==prevDepth;
  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],top?stepK:inner);''')
rep('  int n=min(invK,nr[v]);','  int n=min(top?invK:inner,nr[v]);')
rep('span?nextK:0','span?(top?nextK:nt):0')
s=s.replace('"DP","7"','"DP","10"').replace('"STA",".62"','"STA",".49"').replace('"MERIT","0"','"MERIT",".65"').replace('"WR",".9"','"WR",".92"').replace('"K","2"','"K","1"').replace('"PROBE","20"','"PROBE","16"').replace('"PH","3"','"PH","1"').replace('"FREQ","6"','"FREQ","4"')
put("lab.cpp")
