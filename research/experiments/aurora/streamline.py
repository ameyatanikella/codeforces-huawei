# A child is evaluated before descent with the exact same permutation,
# including its penalty. Carry the already verified integer forward.
change('double pressure,int depth){\n int old=w.before(m);','double pressure,int depth,int v=1000000){')
change(' int v=w.delta(s,m,old,no);',' if(v==w.forbidden)v=w.delta(s,m,w.before(m),no);')
change('Move more;int arg1=N,arg2=N;', 'Move more;int arg1=N,arg2=N,charge=0;')
change('best=gain;more=h;remain=val;', 'best=gain;more=h;remain=val;charge=p;')
change('if(chainStep(s,w,more,remain,price,pressure,depth-1))', 'if(chainStep(s,w,more,remain,price,pressure,depth-1,charge))')
# If the two next rotations are identical, the second evaluation can
# neither succeed nor improve the best score left by the first one.
change('    if(k==a||k==b)continue;', '''    if(k==a||k==b||(side&&k==k0))continue;''')
# Validate both ends of the displaced block before fetching arc data.
change('    if(!w.freeAll&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8))continue;','''    if(!w.freeAll&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8||w.HIK[C-1]+D-C>8||w.LOK[D-1]+C-L>8))continue;''')
