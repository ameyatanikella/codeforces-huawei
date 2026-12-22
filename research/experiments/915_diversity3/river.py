from build import *
s=(d/'nearest.cpp').read_text()
def river(rule,condition,offset):
 return s.replace('    State b=BEST;', '''    bool live=RULE;
    State b=live?s:BEST;'''.replace('RULE',rule)).replace('    net.solve(b,deadline,max(0,net.n-960));','''    net.solve(b,deadline,max(0,net.n-(live?WIDTH:960)));
    if(live&&b.F()>s.F()+1e-12&&CONDITION){
     s=b;
     if(soft)win.total=0,win.init(s);
    }'''.replace('WIDTH',str(offset)).replace('CONDITION',condition))
v={'river':river('frac<.86','true',960),'stream':river('frac<.93','b.F()>BEST_F-.002',512),'delta':river('frac>.67&&frac<.82','true',1440),'ford':river('frac>.78&&frac<.94','true',640)}
compile_cases(v,sys.argv[1:])
