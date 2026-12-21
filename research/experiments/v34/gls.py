exec(open('make.py').read())
pre('static State BEST;',load('gls'))
edit(' double f=s.F();\n if(f>BEST_F){\n  BEST_F=f;\n  BEST=s;', ''' double f=s.F();
 if(f+debt*.000002<=BEST_F)return;
 int marked=debt?breakage(s):0;
 f+=marked*.000002;
 if(f>BEST_F){
  BEST_F=f;
  BEST=s;BEST.Ei-=marked;BEST.syncGE();''')
pre(' auto closeWindows=[&](){',load('trigger'))
pre('  soft=false;','  if(debt)surcharge(s,false);')
pre('    double u=frac/stopsoft;', '''    if(frac>when&&frac<offM&&iters%everyM==0)surcharge(s,true);
    if(frac>=offM&&debt)surcharge(s,false);''')
Path('gls.cpp').write_text(s)
