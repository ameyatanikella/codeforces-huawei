"""Invalid-output checks with tiny costs that can be audited by hand."""
from pathlib import Path
import subprocess, tempfile, os
sc=Path(os.environ['D'],'score')
with tempfile.TemporaryDirectory() as tmp:
 f=Path(tmp,'ex.in'); out=Path(tmp,'ex.out')
 # Cost of 1 2 3 is 15 fixed plus 3 pairwise. The order 1 3 2 costs 27.
 f.write_text('3 1 18\n0 1 1 1\n0 1 1 1\n0 10 1 1\n'+'0 0 0\n'*6+'1\n1 2\n1 3\n1 3\n1 3\n')
 for order,reason in [('1 2 3','valid: yes'),('1 2 2','duplicate agent'),('2 1 3','precedence constraint violated'),('1 2 3 1','extra output token'),('1 3 2','token-cost budget exceeded')]:
  out.write_text(order)
  z=subprocess.run([sc,f,out],capture_output=True,text=True)
  assert reason in z.stdout,(order,z.stdout)
  print(order,reason)
