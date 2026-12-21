exec(open('core.py').read())
pre(' const double lose=2.4;', ''' const int odds=atoi(envs("ODDS","8"));
 const double recoverW=atof(envs("REC",".35")),relaxAt=atof(envs("AT",".46"));''')
rep('   if(diff==WindowPenalty::forbidden||reject(diff))continue;', '''   if(diff==WindowPenalty::forbidden||reject(diff)){
    if(!m.type&&fraction>=relaxAt&&int(rng.s>>29&15)<odds){
     int total=diff==WindowPenalty::forbidden?win.delta(s,m,old,[](int){return false;}):diff;
     if(total!=WindowPenalty::forbidden)rescue(recoverW*pressure*total);
    }
    continue;
   }''')
pre('static int tick,timeoutR;', '''static int reroute,penStep;''')
pre(' const double lose=2.4;', ''' reroute=atoi(envs("ALT","0"));penStep=atoi(envs("MIN","1"));''')
pre(' if(g>0){\n  int u=s.p[g-1]', ''' if(reroute&&v>=penStep&&w.total){
  int i=m.a;
  if(m.b-m.a>m.c+1-m.b)i=m.a;
  else i=cuts[1];
  int step=reroute==1?0:1;
  if(w.D[i]&&i+step<N&&i+step>0)g=i+step;
 }''')
put("lab.cpp")
