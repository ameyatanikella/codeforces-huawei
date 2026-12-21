exec(open("trellis.py").read())
rep('  for(int j=0;j<m;j++)if(int(net.size*(j+1.)/m)!=int(net.size*(double)j/m)){','''  int first=atoi(envs("FROM","0"))*m/100,last=atoi(envs("TO","100"))*m/100;
  for(int j=first;j<last;j++)if(int(net.size*(j-first+1.)/(last-first))!=int(net.size*(double)(j-first)/(last-first))){''')
