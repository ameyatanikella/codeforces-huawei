exec(open("strand.py").read())
rep('struct Strands{','struct Strands{\n vector<int>sol;')
rep('  assert(!position&&validOrder(ans));','  assert(!position&&validOrder(ans));sol=ans;')
