exec(open("breadth.py").read())
rep('double q=min(.95,a*pow(z,b)+c);','''double q=max(.003, -expm1(-a*pow(z,b))+c);
  if(short0>0)q=min(short0,q);''')
rep('double blend=atof(envs("DIFF",".55"))','double blend=atof(envs("DIFF",".46"))')
