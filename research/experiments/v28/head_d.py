from pathlib import Path
from shrink import compact
import re,collections
exec(open("base.py").read())
s=Path('release.cpp').read_text()
rep('Routing v28.', 'Routing v28d.')
# Carry forward the exact penalty of the chosen provisional move. It
# was just computed at the unchanged parent and is still valid.
rep('double price,double pressure,int depth){\n int old=w.before(m);', 'double price,double pressure,int depth,int known=-10000000){\n int old=w.before(m);')
rep(' int v=w.delta(s,m,old,no);', ' int v=known==-10000000?w.delta(s,m,old,no):known;')
rep('  Move more;int arg1=N,arg2=N;', '  Move more;int arg1=N,arg2=N,pen=0;')
rep('best=gain;more=h;remain=val;', 'best=gain;more=h;remain=val;pen=p;')
rep('chainStep(s,w,more,remain,price,pressure,depth-1)', 'chainStep(s,w,more,remain,price,pressure,depth-1,pen)')
pre(' int v=known==-10000000?w.delta(s,m,old,no):known;', ''' // A child starts in exactly the state in which the parent
 // priced its winning continuation. Reuse that penalty.''')
