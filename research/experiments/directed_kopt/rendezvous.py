from matched import compare as show_paired
from extensions import *
from balanced_clock import test
n='lkrendezvous'
def design(mode=None,parent=None):
 z=parent or extend(4)
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static int extraSteps;',source('rendezvous')+'static int extraSteps;')
 sub('  tc=reply.entries(s,g,options,tc);','''  tc=reply.entries(s,g,options,tc);
  int priorCount=tc;
  tc=rendezvous.extra(s,g,options,tc,depth);
  if((rendezvous.mode&16384)&&tc>priorCount)trials=max(4,trials-(tc-priorCount));
  if(rendezvous.mode&32768)trials=span?12:0;''')
 sub('    h.dC=(s.PO[k]-po)*P2-(s.PP[k]-pp)*O2;', '''    h.dC=(s.PO[k]-po)*P2-(s.PP[k]-pp)*O2;
    bool emitted=(rendezvous.mode&8192)?t<0&&~t<tc-priorCount:t< -priorCount;
    if(emitted){
     auto &q=rendezvous;
     if((++q.tried%1021==1)&&(q.mode&65536))q.verify(s,h);
    }''')
 sub('    auto trial=reply.record(s,h,g);','    rendezvous.immediate+=emitted;\n    auto trial=reply.record(s,h,g);')
 sub('     best=gain;more=h;remain=val;arg1=x;arg2=y;','     rendezvous.advanced+=emitted;\n     best=gain;more=h;remain=val;arg1=x;arg2=y;')
 if mode is None:
  sub(' scan=2;term=.6;', ' rendezvous.mode=atoi(envs("STUDY","0"));scan=2;term=.6;')
  sub('purse.reset();closeWindows();',r'''auto &rk=rendezvous;
 fprintf(stderr,"fork %ld %ld %ld %ld %ld %ld %ld %ld\n",iters,accepted,rk.calls,rk.proposed,rk.tried,rk.immediate,rk.advanced,rk.checked);
 purse.reset();closeWindows();''')
 else:
  z=cut(z,' int mode=0;\n long calls=0,proposed=', ' int extra(const State&s,',f' static constexpr int mode={mode};\n')
  z=cut(z,' void verify(const State&s,const Move&m){\n  ++checked;vector<int>', '} rendezvous;')
  z=cut(z,'    bool emitted=(rendezvous.mode&8192)?','   // Concavity bounds')
  for a in ['++calls;\n  int used=base','proposed+=used-base;','rendezvous.immediate+=emitted;','rendezvous.advanced+=emitted;']:sub(a,'int used=base' if 'used=base'in a else '')
  assert not any(w in z for w in ('abort();','STUDY','fprintf(stderr'))
 return z
def stats(tag):
 checks=0
 for q in sorted(next(iter(read([tag]).values()))):
  if not q.startswith(n+':'):continue
  rows=[list(map(int,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+q+'.log')]
  checks+=sum(u[-1]for u in rows);v=list(map(st.mean,zip(*rows)))
  print(q,'iters %.2f M accept %.1fk calls %.1fk proposals %.1fk tried %.1fk closed %.0f advanced %.0f'%(v[0]*1e-6,*[x/1.e3 for x in v[1:5]],v[5],v[6]))
 print('recomputed',checks)
def proof():
 tag='lkrendezvousproof';write(n,design());cc(n)
 trial(tag,'balance36',1,[n+':'+str(65536+x)for x in [1,2,4,8,16,32,64,128,2048,2096,4096,8192,16384,32768]],.69,528269,include={1,2,3,5,6,7,8,10,11,12,13,15,16,17,18,21,22,23,25})
 stats(tag)
def pilot():
 tag='lkrendezvous_a'
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,2049,2050,2052,4096,8192,16384,32768,32816,18432,16448]
 test(tag,'balance36',0,[n+':'+str(i)for i in modes]+['judge403035776']+['pathlk'+str(v)for v in [26,34,36,46,47,48,49,50,51,52,53,54,55,56]if(g/('pathlk'+str(v))).exists()],3.6,110932)
 stats(tag);report([tag])
if __name__=='__main__':
 from sixpace import use_recent
 proof();use_recent();pilot()
