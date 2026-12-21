from pathlib import Path
s=Path('fitposterior.cpp').read_text().replace('int D=28','int D=43').replace('"staticIn"','"staticIn","time","first","beta","avgT","warm","cold","odds","wall","var","score","hard","tokens","risk","incr","z"')
s=s[:s.index('  go("base"')]+'''  vector<int> a{0,1,2,3,4,5,6,7,8,9,11,18,19,26,27};
  go("start",a);
  auto c=a;
  c.insert(c.end(),{37,38,39,40,41,42});go("deriv",c);
  a.insert(a.end(),{28,29,30,31,32,33,34,35,36});go("time",a);
  a.insert(a.end(),{37,38,39,40,41,42});go("full",a);
 }
 fclose(out);
}
'''
Path('fitresponse.cpp').write_text(s.replace('posterior_weights','response_weights'))
exec(Path('postset.py').read_text().replace('posteriorfit','responsefit').replace('teachposterior','teachresponse'))
