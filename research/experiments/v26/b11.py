exec(open('b10.py').read().rsplit('put("lab.cpp")',1)[0])
rep('const double cooldown=1,stopsoft=.955,CH=.12;', '''const double cooldown=atof(envs("COOL","1")),stopsoft=.955,CH=.12;
 const double smoothStart=atof(envs("SM",".0")),rate0=atof(envs("RATE","1.25")),coW=atof(envs("COST",".58"));''')
rep('const double factor=1.25,initprice=.58;','const double factor=rate0,initprice=coW;')
rep('     prevDepth=fraction>=origin?layers:0;', '''     prevDepth=fraction<origin?0:smoothStart?min(layers,1+int(layers*(fraction-origin)/smoothStart)):layers;''')
rep('d+coin,price,pressure,fraction>=origin?layers:0','d+coin,price,pressure,prevDepth')
rep(' const double ramp=atof(envs("Y","4.5")),pivot=.15;', ' const double ramp=atof(envs("Y","4.5")),pivot=atof(envs("PIV",".15"));')
s=s.replace('"MERIT","0"','"MERIT",".65"').replace('"WR",".76"','"WR",".92"').replace('"DP","5"','"DP","7"')
put("lab.cpp")
