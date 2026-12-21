from jump import *
code=jump(counts(base()))
code=sub(code,'  if(p==s.p)return false;', '''  testedOrder=p;available=room;drawn=loss;estimated=origin;
  if(p==s.p)return false;''')
code=sub(code,'struct Paths {','static vector<int>testedOrder;static double available,drawn,estimated;\nstruct Paths {')
write('testing',code)
