change('int v=w.delta(s,m,old,no);','''int v=w.delta(s,m,old,[&](int z){
  return room-pressure*z< -extension-limitR*scal;
 });''')
