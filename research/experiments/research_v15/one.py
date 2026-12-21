from pathlib import Path as P
s=P('crossover.cpp').read_text()
s=s.replace('void cross(',P('one.inc').read_text()+'\nvoid cross(')
s=s[:s.index(' long long full=')]+''' One audit;
 audit.solve(a,b,cycles,max(points(x),points(y)));
 cout<<id<<','<<s<<','<<t<<','<<audit.total<<','<<audit.distinct<<','<<audit.windowOK<<','<<audit.valid<<','<<audit.beats<<','<<setprecision(14)<<audit.base<<','<<audit.best<<'\\n';
}
'''+s[s.index('int main('):]
s=s.replace('for(bool slot:{false,true})','for(bool slot:{false})')
P('one.cpp').write_text(s)
