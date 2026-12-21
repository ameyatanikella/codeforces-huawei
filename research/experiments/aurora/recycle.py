# A costly replay of a recently failed root should only run when its
# context or available credit has improved. Store the endpoints in
# route order, so a changed neighbor automatically invalidates it.
inject('static bool chainStep(','''struct Miss{unsigned key; int time; float credit;};
static Miss misses[65536];''')
change('    if(d+grant>bump&&precedenceBlock(s,m)){','''    if(d+grant>bump&&precedenceBlock(s,m)){
     unsigned h=0;
     for(int k:{m.a,m.b,m.c+1})h=h*2621441u+(s.at(k-1)+1)*512+s.at(k)+1;
     auto&memo=misses[(h*2654435761u)>>16];
     double credit=d+coin+pressure*old;
     if(memo.key==h&&tick-memo.time<timeoutR&&credit<=memo.credit)return;''')
change('++accepted;if(!win.total)offerBest(s);\n     }','++accepted;if(!win.total)offerBest(s);\n     }else memo={h,tick,(float)credit};')
change('    mirror(s,win,shortlist);','    mirror(s,win,shortlist);memset(misses,0,sizeof misses);')
# Use the existing debt ceiling on the first rotation, before mutation.
change('int v=w.delta(s,m,old,no);','''int v=w.delta(s,m,old,[&](int z){
  return room-pressure*z< -extension-limitR*scal;
 });''')
