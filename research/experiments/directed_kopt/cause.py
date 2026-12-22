from common import *
from parts import explain
methods=['same','relief','reply','memo','filter','purse','history','drift','arch','pivot','reversal','backup','prices','extra','dynamic','coalitions','merge','pressure','active','chain']
def spec():
 z=base()
 def sub(a,b,expected=1):
  nonlocal z
  assert z.count(a)==expected,(a,z.count(a));z=z.replace(a,b)
 sub('static bool retried;','static int dropped;\nstatic bool retried;')
 sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  dropped=atoi(envs("STUDY","0"));
  recent.count=''')
 sub('if(frac>=.12&&frac<.959)relief.update','if(dropped!=1&&frac>=.12&&frac<.959)relief.update')
 sub('tc=reply.entries(s,g,options,tc);','if(dropped!=2)tc=reply.entries(s,g,options,tc);')
 sub('if(cell.when&&cell.key==index','if(dropped!=3&&cell.when&&cell.key==index')
 sub('if(filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump,win,pressure)&&precedenceBlock(s,m)){','if((dropped==4?d+grant>bump:filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump,win,pressure))&&precedenceBlock(s,m)){')
 sub('if(!(iters&4095))purse.sample','if(dropped!=5&&!(iters&4095))purse.sample')
 sub('int tc=chronicle.moves(s,g,options,scene);','int tc=dropped==6?0:chronicle.moves(s,g,options,scene);')
 sub('if(frac>=startLag)ratio*=goalTune', 'if(dropped!=7&&frac>=startLag)ratio*=goalTune')
 sub('if(soft&&frac>=archStart','if(dropped!=8&&soft&&frac>=archStart')
 sub('if(soft&&dual.mode','if(dropped!=9&&soft&&dual.mode')
 sub('if(soft&&frac>=reflect','if(dropped!=10&&soft&&frac>=reflect')
 sub('const bool branch=depth&&!retried;','const bool branch=depth&&dropped!=11&&!retried;')
 sub('if(!net.n&&frac>=net.next){','if(dropped!=12&&!net.n&&frac>=net.next){')
 sub('if(mainPass)price=1.0+initprice*extra','if(mainPass)price=1.0+(dropped==13?0.:initprice)*extra')
 sub('if(!win.freeAll&&(iters&65535)==0)win.adjust(s);','if(dropped!=14&&!win.freeAll&&(iters&65535)==0)win.adjust(s);')
 sub('if((iters&8191)==0)updateCoalitions(s,rng);','if((iters&8191)==0){updateCoalitions(s,rng);if(dropped==15)fill_n(coalFwd,N,1),fill_n(coalBwd,N,1);}')
 sub('if(mainPass&&shortlist&&frac>=nextMerge','if(dropped!=16&&mainPass&&shortlist&&frac>=nextMerge')
 sub('bool soft=mainPass&&shortlist&&s.cost<=B;','bool soft=mainPass&&shortlist&&s.cost<=B;')
 sub('control=clamp(control*exp(', 'control=dropped==17?1.:clamp(control*exp(')
 sub('if(mainPass){\n  dropped=atoi(envs("STUDY","0"));','if(mainPass){\n  dropped=atoi(envs("STUDY","0"));if(dropped==18)activeP=0;')
 sub('if(m.type||fraction<pivot)return;','if(dropped==19||m.type||fraction<pivot)return;')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"time %ld %ld %.5f %.7f\n",iters,accepted,elapsed(),100*exp(BEST_F)/U);
 purse.reset();closeWindows();''')
 return z
def display(tags):
 d=read(tags)
 def numbers(i,key):
  return [float(r['lkcause:'+str(i)][key])for r in d.values()]
 def task(i):
  rows=[]
  for key,r in d.items():
   h=(g/key[0]/(key[1]+'_lkcause:'+str(i)+'.log')).read_text().split()
   rows.append(list(map(float,h[1:])))
  return list(map(st.mean,zip(*rows)))
 print('removed   diff  SE    drop-best/worst    w/l  Msteps acceptedK')
 for i,n in enumerate(methods):
  a=[25*(float(r['lkcause:'+str(i)]['points'])-(float(r['dunlin']['points'])+float(r['dunlin~']['points'])+float(r['lkcause:0']['points']))/3)for r in d.values()]
  p=task(i)
  print('%-11s %+.3f %.3f %+.3f %2d/%2d  %.2f  %.0f'%(n,st.mean(a),st.stdev(a)/len(a)**.5,st.mean(sorted(a)[2:-2]),sum(x>1e-8 for x in a),sum(x< -1e-8 for x in a),p[0]/1e6,p[1]/1e3))
if __name__=='__main__':
 n='lkcause';write(n,spec());cc(n);tags=[]
 for tag,family,seed,tl in [('lkcause_a','balance3',502152,2.74),('lkcause_b','balance4',1493728,3.41)]:
  trial(tag,family,1,[n+':'+str(i)for i in range(len(methods))],tl,seed)
  tags.append(tag);display(tags)
