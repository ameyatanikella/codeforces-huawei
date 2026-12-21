exec(open("b7.py").read().rsplit('put("lab.cpp")',1)[0])
pre('static int nextK,stepK;', '''static unsigned short rootDead[505][505];''')
pre(' const double lose=2.4;', ''' const int back=atoi(envs("BACK","12")),kind=atoi(envs("KIND","0"));''')
rep('     prevDepth=fraction>=origin?layers:0;', '''     auto& flag=rootDead[s.p[m.a]][kind==0?s.p[m.c]:kind==1?s.p[m.b]:s.p[m.b-1]];
     if(uint16_t(tick-flag)<back)return;
     prevDepth=fraction>=origin?layers:0;''')
rep('      ++accepted;if(!win.total)offerBest(s);\n     }','''      ++accepted;if(!win.total)offerBest(s);
     }else flag=tick;''')
s=s.replace('"FOC","1"','"FOC","3"').replace('"CT",".35"','"CT",".6"').replace('"LIFE","6"','"LIFE","17"')
put("lab.cpp")
