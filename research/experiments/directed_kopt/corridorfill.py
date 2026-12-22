from matched import compare as show_paired
from marchrelease import deepMove
from extensions import *
from balanced_clock import test
n='lkcorridor'
def build(mode=None,parent=None):
 z=parent or deepMove(32)
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 block=source('corridorfill')
 if mode is not None:
  block=block.replace(' int plan=0,stamp=0,serial=0;',f' static constexpr int plan={mode};int stamp=0,serial=0;')
  block=cut(block,' double spent=0;long proposals=',' struct Entry')
  block=cut(block,'  if(plan&65536){','  opt[tc++]=')
  for t in ['double started=elapsed();','spent+=elapsed()-started;','++proposals;']:block=block.replace(t,'')
 sub('static int extraSteps;',block+'static int extraSteps;')
 sub('   if(soft&&frac>=archStart','''   if(soft&&fillGap.plan&&(!(iters&(fillGap.plan&8192?16383:fillGap.plan&16384?131071:65535))||!fillGap.stamp))fillGap.refresh(s,frac);
   if(soft&&frac>=archStart''')
 sub('    purse.reset();mirror(s,win,shortlist);','    purse.reset();mirror(s,win,shortlist);fillGap.stamp=0;')
 sub('  tc=reply.entries(s,g,options,tc);','  tc=reply.entries(s,g,options,tc);\n  tc=fillGap.suggest(s,g,options,tc);')
 sub('  if(z<low)g=k,low=z;', '''  if(fillGap.plan&64)z-=.54*fillGap.fix(x,y,scal);
  if(z<low)g=k,low=z;''')
 sub('     return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);','''     double base=q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);
     if(fillGap.plan&128)base+=.52*fillGap.fix(x,y,scal);
     if(fillGap.plan&256)base=max(.59*base,fillGap.fix(x,y,scal));
     return base;''')
 sub('if(frac>=.12&&frac<.959)relief.update(s,frac);','''if(frac>=.12&&frac<.959){
     relief.update(s,frac);
     if(fillGap.plan&512)for(int u=0;u<N;u++)for(int v=0;v<N;v++)
      relief.rebate[u][v]=float(max(double(relief.rebate[u][v]),.59*relief.strength*fillGap.fix(u,v,scal)));
    }''')
 if mode is None:
  sub(' scan=2;term=.6;', ' fillGap.plan=atoi(envs("STUDY","0"));scan=2;term=.6;')
  sub('    // Complete the exchange first.', '''    if(tc&&t==-tc&&fillGap.stamp&&!(fillGap.plan&1024)){
     auto &e=fillGap.table[u][v];
     fillGap.wins+=e.tag==fillGap.stamp&&options[tc-1].j==s.pos[e.head]&&options[tc-1].k==s.pos[e.tail]+1;
    }
    // Complete the exchange first.''')
  sub('purse.reset();closeWindows();',r'''auto& cc=fillGap;
 fprintf(stderr,"fill %ld %ld %ld %ld %ld %ld %d %.8f\n",iters,accepted,cc.proposals,cc.qualified,cc.exact,cc.wins,cc.maxLen,cc.spent);
 purse.reset();closeWindows();''')
 else:assert all(x not in z for x in ['STUDY','abort();','fprintf(stderr'])
 return z
def stats(tag):
 checks=0
 for q in sorted(next(iter(read([tag]).values()))):
  if not q.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+q+'.log')]
  avg=list(map(st.mean,zip(*rows)));checks+=sum(v[4]for v in rows)
  print(q,'iters %.2fM proposals %.0f viable %.0f profitable %.0f max %d time %.1fms'%(avg[0]*1.e-6,avg[2],avg[3],avg[5],max(v[6]for v in rows),1000*avg[-1]))
 print('checked',int(checks))
def proof():
 tag='lkfillproof';write(n,build());cc(n)
 trial(tag,'balance42',1,[n+':'+str(65536+i)for i in [1,2,4,8,16,32,64,128,256,512,2048,4096,8192]],.736,889094,include={1,2,3,5,6,7,8,11,12,13,14,15,16,17,18,20,21,22,23,25})
 stats(tag)
def pilot():
 assert len(read(['lkfillproof']))==20
 tag='lkfill_a'
 modes=[0,1,2,4,8,16,32,64,128,256,512,2048,4096,8192,16384,145,210,576,832]
 from sixpace import use_recent
 use_recent()
 test(tag,'balance44',0,[n+':'+str(i)for i in modes]+['judge403035776']+['pathlk'+str(v)for v in [26,36,47,51,55,58,60,61,62,63,64]if(g/('pathlk'+str(v))).exists()],3.6,639104)
 stats(tag);report([tag])
if __name__=='__main__':pilot()
