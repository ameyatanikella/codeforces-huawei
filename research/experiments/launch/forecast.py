exec((d/'both.py').read_text())
s=s.replace('int main(){',(d/'forecast.inc').read_text()+'\nint main(){')
s=s.replace('int rounds=atoi(envs("ENDS","6"));','''int rounds=atoi(envs("ENDS","1"));
 if(N>25){
  int width=atoi(envs("WIDTH","12")),directions=atoi(envs("DIR","2"));
  double price=atof(envs("COST","1.25")),weight=atof(envs("NEXT",".60")),urg=atof(envs("URG",".08"));
  for(int j=0;j<directions&&elapsed()<TL*.085;j++)
   seeds.push_back({"forecast",forecast.run(width,j&1,price,weight,urg,grow,TL*.115)});
 }''')
