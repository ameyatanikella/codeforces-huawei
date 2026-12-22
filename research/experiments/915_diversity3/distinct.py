from build import *
s=(d/'crowd.cpp').read_text()
def separate(s,rule,cost):
 s=s.replace('  double second=best,credit=0.;','  double second=best,credit=0.;int prevI=-1,prevJ=-1;')
 return s.replace('    if(gain>best){\n     if(branch)backup=more,second=best,credit=remain;', '''    bool twin=RULE;
    if(gain>best){
     if(branch&&(!twin||best-FEE*scal>second))backup=more,second=best-(twin?FEE*scal:0.),credit=remain;
     prevI=i;prevJ=j;'''.replace('RULE',rule).replace('FEE',str(cost))).replace('    }else if(h.a!=more.a||h.b!=more.b||h.c!=more.c){\n     backup=h;second=gain;credit=val;', '''    }else if((h.a!=more.a||h.b!=more.b||h.c!=more.c)&&(!twin||gain-FEE*scal>second)){
     backup=h;second=gain-(twin?FEE*scal:0.);credit=val;'''.replace('FEE',str(cost)))
v={'different':separate(s,'i==prevI&&j==prevJ',.12),'reversecut':separate(s,'(i==g)==(prevI==g)',.08),'partners':separate(s,'(i==prevI&&i!=g)||(j==prevJ&&j!=g)',.24),'diverge':separate((d/'policy.cpp').read_text(),'i==prevI&&j==prevJ',.16)}
compile_cases(v,sys.argv[1:])
