exec(open("b7.py").read().rsplit('put("lab.cpp")',1)[0])
code=open("b6.py").read().split('\n',1)[1].rsplit('put("lab.cpp")',1)[0]
exec(code)
code=open('b1.py').read().split('\n',1)[1].split('pre(\' BADN=0;')[0]
code=code.replace(" nextK=48;stepK=4;",' nextK=atoi(envs("NK","48"));stepK=atoi(envs("SK","4"));')
code=code[:code.index("rep('   applyMove(s,h);")] + "rep('   if(gain>0){applyMove(s,h);','   if(gain>0){if((avoid&2)&&cycle(s,h,false))continue;cycle(s,h,true);applyMove(s,h);')\n"+code[code.index("rep('   applyMove(s,m);"):]
exec(code)
s=s.replace('DP","2','DP","5').replace('START",".45','START",".65').replace('BOUND","2.8','BOUND","2.2').replace('X","2.8','X","2.2').replace('RAMP","2','RAMP","4').replace('K","64','K","8').replace('AV","3','AV","7').replace('FAN","12','FAN","7').replace('NG","0','NG","1').replace('M","5','M","3')
put('lab.cpp')
