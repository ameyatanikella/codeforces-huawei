"""Only for Custom Invocation. No output from the contest data is used.
Input a synthetic distribution and a window test mode, e.g. 1 8 or 1 0."""
from falcon import *
from throughput import timed
from blink import blink
from account import account
import inspect
def meter():
 sandbox=account.__globals__.copy()
 expr=inspect.getsource(account).replace(" turn(s,w,inv,-v);return false;"," turn(s,w,inv,-v);cell={index,tide.at,budget};return false;")
 expr=expr.replace("turn(s,w,inv,-v);}return false;","turn(s,w,inv,-v);}cell={index,tide.at,budget};return false;")
 expr=expr.replace(" purse.reset();closeWindows();","purse.reset();closeWindows();")
 exec(expr,sandbox)
 z=timed(blink(falcon()),'meter')
 z=sandbox['account'](z)
 z=z.replace('   printf("meter p%d %d %d init %.4f score %.5f ",','   printf("meter p%d %d %d init %.4f score %.5f ",')
 a=z.index('  for(int i=0;i<4;i++){',z.index('struct Account{'))
 e=z.index('} account;',a)
 z=z[:a]+'''  for(int i=1;i<4;i++)for(int j=0;j<36;j++)row[0][j]+=row[i][j];
  ll *x=row[0];
  printf("w%d timers ms %.0f %.0f %.0f %.0f %.0f %.0f %.0f %.0f roots %lld depth %.2f wins %lld ",fastwindow,x[2]*1.e-6,x[5]*64.e-6,x[6]*64.e-6,x[8]*64.e-6,x[12]*64.e-6,x[15]*64.e-6,x[26]*64.e-6,x[30]*1.e-6,x[1],x[3]/double(x[1]+1),x[16]);
 }
'''+z[e:]
 z=z.replace('++time[1]%8==1','++time[1]%64==1')
 z=z.replace(' (void)ignored;', ' (void)ignored;fastwindow=8;ignored=scanf("%d",&fastwindow);')
 z=z.replace(' fastwindow=atoi(envs("MODE","0"));','')
 z=z.replace('account.show();purse.reset();closeWindows();','iterations=iters;accepted0=accepted;win0=account.cur[16];account.show();purse.reset();closeWindows();')
 z=z.replace('tries0,win0,100*exp(BEST_F)', 'tries0,account.row[0][16],100*exp(BEST_F)').replace('chains %ld accepted %ld pts','chains %ld accepted %lld pts')
 z=z.replace('++tries0;prevDepth','++tries0;prevDepth')
 z=z.replace('   if(soft&&frac>=reflect','   if(soft&&frac>=reflect')
 z=z.replace('   anneal(cur,rng,TL*cutoff,.7);','   chronicle.active=mobility>.26*N*N&&M<2*N;anneal(cur,rng,TL*cutoff,.7);')
 assert all(t in z for t in ['time+26','iterations=iters','account.show','++tries0;','scanf("%d",&fastwindow)','time[16]','cell={index,tide.at,budget}','chronicle.active=mobility'])
 return z
if __name__=='__main__':
 z=meter()
 squeeze('meter',z,540,66300)
 from light import ps,ast
 file=b/'meter_min.cpp'; mp=file.with_suffix('.map')
 names=ast.literal_eval(mp.read_text())
 restore={names.pop(x):x for x in ('vector_size','memcmp','pow','time_point','duration_cast','nanoseconds','count') if x in names}
 file.write_text(ps.lex.sub(lambda m:restore.get(m[0],m[0]),file.read_text()))
 mp.write_text(repr(names))
 assert ps.cr(file.read_text())<=65536
 t=(b/'meter_min.cpp').read_text();v=0
 for u in ''.join(t.split()):v=(31*v+ord(u))&0xffffffff
 print('meter',len(t),v)
