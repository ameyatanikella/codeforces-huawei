exec(open('b7.py').read().rsplit('put("lab.cpp")',1)[0])
cut(' const double loosen=', ' const int liftR=5;')
cut('    if(d+grant<=bump){','     prevDepth=', '    if(d+grant>bump){\n')
pre('static int nextK,stepK;', '''static double localW,floorW;static int pursue,post;''')
pre(' const int liftR=5;', ''' localW=atof(envs("MERIT","0"));floorW=atof(envs("LOW","0"));post=atoi(envs("POST","1"));pursue=atoi(envs("KEEP","0"));''')
rep('  double z=sv(x,y)*s.invQG-.002*rv(x,y);','''  double z=sv(x,y)*s.invQG-.002*rv(x,y)-localW*(res[x]+bid[y]);''')
rep('  Move more;', '''  Move more,winner;int dw=0;double improved=0;''')
rep('   if(gain>0){if(!precedenceBlock(s,h))continue;}\n   else{','''   if(gain>0){
    if(!precedenceBlock(s,h))continue;
    if(!depth||(!post&&pursue==0)){applyMove(s,h);w.update(s,h,p);return true;}
    if(gain>improved){winner=h;dw=p;improved=gain;}
    if(!pursue)continue;
   }
   {''')
rep('    gain+=min(ceiling,weightR*opt);','    gain+=min(ceiling,weightR*opt)-floorW*scal;')
rep('   if(gain>0){applyMove(s,h);w.update(s,h,p);return true;}','')
rep('  if(more.b&&chainStep(s,w,more,remain,price,pressure,depth-1))return true;', '''  if(more.b&&(!winner.b||(pursue&&best>improved))&&chainStep(s,w,more,remain-improved,price,pressure,depth-1))return true;
  if(winner.b){applyMove(s,winner);w.update(s,winner,dw);return true;}''')
put("lab.cpp")
