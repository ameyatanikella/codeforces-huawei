"""Train an incremental fit from contraction fees and assignment regrets."""
from poolread import *
from audit import harness
import calendardata,refitcalendar,calendarfit,inspect
def code():
 return source('calendar')+source('exclusion')+source('blockfee')+source('marginals').replace('CALENDAR_WEIGHTS',','.join((k/'better_coef.txt').read_text().split()))
def generate(fitted=False):
 z=base()
 c=z[z.index('static vector<vector<int>>preferred;'):z.index('struct LinkHistory{')]
 trial=source('calendarbench').replace('cal.prepare();','marginals.prepare(cal,'+('true'if fitted else 'false')+');')
 trial=trial.replace('auto x=cal.describe(u,v);','auto x=marginals.features(cal,u,v);').replace('double p=cal.edge[u][v]*cal.d[u]*cal.a[v];','double p=marginals.p[u][v];')
 return harness(c+code()+trial,'collectData()')
def trainer():
 z=refitcalendar.repaired().replace('w[17]=1.;','w[1]=1.;')
 i=z.index('    double v=method==0?')
 h=z.index('    key[i]=v;',i)
 z=z[:i]+'''    double v=method==0?-x[4]+.00001*x[1]:method==1?x[1]-3*x[16]:method==2?x[1]:method==3?t.dot(model):x[1]-4.*x[4];
'''+z[h:]
 return z.replace('method==2?x[18]:prob(v)','method==2?x[2]:prob(v)')
def run(fitted=False):
 where='logregret'if fitted else 'rawregret'
 name='lk'+where
 src=inspect.getsource(calendardata.collect).replace('schedules',where).replace('lkcalendarbench',name)
 scope=dict(vars(calendardata));scope['generate']=lambda:generate(fitted)
 exec(src,scope);scope['collect']()
 n='secondfit'
 write(n,trainer())
 src=inspect.getsource(calendarfit).replace('schedules',where).replace('calendartrain',n).replace('calendar_coef.txt',where+'_coef.txt').replace('calendar_test.csv',where+'_test.csv')
 src=src.replace("'raw','dual+tax','mass','fitted','dual'","'regret','slot fee','calendar','augmented','direct mix'")
 scope={'__name__':'train'}
 exec(src,scope)
 scope['fit']()
if __name__=='__main__':
 assert 'arcs 'in (j/'validate_marginals.log').read_text()
 run()
 run(True)
