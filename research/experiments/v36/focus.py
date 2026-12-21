exec(open('slim.py').read())
rep(' rare=10;activeP=2;', ' rare=atoi(envs("RARE","14"));activeP=atoi(envs("ACTIVE","11"));')
rep(' const double factor=1.25,initprice=.58;', ' const double factor=atof(envs("FACTOR","1.8")),initprice=.58;')
rep('static int rare,activeP;', 'static int rare,activeP,incite=atoi(envs("OLD","4")),nearby=atoi(envs("NEAR","0")),dyn=atoi(envs("DYN","0"));')
rep(' if(((r>>48)&3)==0&&recent.count>=4){', ' if(int((r>>45)&15)<incite&&recent.count>=4){')
rep(' if(!(a>>47&3)&&recent.count>=4){', ' if(int((a>>45)&15)<incite&&recent.count>=4){')
rep(' if(y==x||y==x+1)return false;\n bool left=x<y;', ''' if(y==x||y==x+1)return false;
 if(nearby&&abs(y-x)>nearby&&((r>>34)&3))return false;
 bool left=x<y;''')
rep(' if(N<4)return;\n static double ev', ''' if(N<4)return;
 if(dyn){
  int c=0;for(int u=0;u<N;u++)c+=trust[u]==16;
  activeP=2+min(13,(dyn*c)/N);
 }
 static double ev''')
