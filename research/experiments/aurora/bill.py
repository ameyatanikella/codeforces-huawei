change('void solve(State&s,double stop,int offset=0){','void solve(State&s,double stop,int offset=0,double price=1.){')
change('s.PO[k]*PIN[ref]*INV_B','s.PO[k]*PIN[ref]*INV_B*price')
change('from.tokens*PIN[z]*INV_B','from.tokens*PIN[z]*INV_B*price')
change('  if(validOrder(ans)&&fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s);','''  if(validOrder(ans)&&scoreF(ans)>s.F()+1e-12){
   if(fullCost(ans)<=B)s.init(ans),offerBest(s);
   else if(price<2.5&&elapsed()<stop)solve(s,stop,offset,price==1.?1.5:2.5);
  }''')
change(' double fee=0.188,',' double costPrice=1.;\n double fee=0.188,')
change('double inv=INV_B/unit;', 'double inv=costPrice*INV_B/unit;')
change('   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);','''   if(fullCost(p)>B)costPrice=min(32.,costPrice*1.35);
   else{
    costPrice=max(1.,costPrice*.91);
    if(scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);
   }''')
