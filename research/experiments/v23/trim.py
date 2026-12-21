replace_section('static bool reconnect(','struct ExchScratch')
replace_section('static void commonInterval','static void exactBudget')
rep('  vector<int>alternate;','')
rep('   alternate.assign(N,-1);','')
rep('   RNG joinsM(rng.s^0x728d03c71832f4d5ULL);','')
rep('N>=30?6:4','N>=30?5:4')
rep('    else if(op==4)targetedPass(cur,joinsM,alternate,tightM,maomStop,cw);','')
replace_section('  if(N>=30&&!BEST.p.empty()&&elapsed()<TL*0.996){','\n }\n const vector<int>&out=', '''  if(!BEST.p.empty()&&elapsed()<TL){
   s=BEST;
   polish(s,TL);
  }''')
rep('4.75/5.8','4.75/4.92')
