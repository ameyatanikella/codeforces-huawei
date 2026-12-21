"""Use the current soft-window route as a reference for a legal DP.
The time is taken out of the walk, and a failed repair has no effect."""
from stow import *
def rescue(z,fixed=None):
 live=fixed is None
 base=buffer(z,None if live else fixed&8191)
 def sub(a,t):
  nonlocal base
  assert base.count(a)==1,(a,base.count(a))
  base=base.replace(a,t)
 if not live:sub('static constexpr int mode='+str(fixed&8191)+';',f'static constexpr int mode={fixed};')
 sub(' void scan(const State&s,int width,int run,bool rev,double until){',' void scan(const State&s,int width,int run,bool rev,double until,bool project=false){')
 sub('  if(!(mode&65536)&&gain<=1.e-12)return;', '  if(p[pick]<-1.e19||(!project&&!(mode&65536)&&gain<=1.e-12))return;')
 if live:
  sub('if(abs(exact-gain)>1.e-7||gain< -1.e-7)abort();','if(abs(exact-gain)>1.e-7||(!project&&gain< -1.e-7))abort();')
  sub(' void show(){',''' int launches=0,complete=0,solved=0,higher=0,lateWins=0;
 void show(){
  fprintf(stderr,"project %d %d %d %d %d\\n",launches,complete,solved,higher,lateWins);''')
  sub('  if(!validOrder(out))abort();','  if(project)++solved;\n  if(!validOrder(out))abort();')
 evt='''   if((stow.mode&16384)&&soft&&win.total&&frac>=projectAt&&frac<.978&&!BEST.p.empty()){
    projectAt=frac+(stow.mode&32768?.022:.059);
    if(s.F()>BEST_F-((stow.mode&131072)?.6:0.)*scale){
     int high=0,low=0;
     for(int i=0;i<N;i++){
      high=max(high,int(win.HIK[i]));low=max(low,int(win.LOK[i]));
     }
     bool back=high>low||(high==low&&stow.rng.range(2));
     int span=max(high,low)<=2&&!(stow.mode&524288)?1:(stow.mode&262144?3:6);
     BEGIN
     stow.scan(s,stow.mode&2?42:stow.mode&1?12:24,span,back,min(deadline,elapsed()+.012),true);
     END
    }
   }
'''
 # A positive upper-window overrun must move earlier, which is
 # unbounded up to width-2 in reverse. The opposite overrun moves later.
 evt=evt.replace('BEGIN','double saved=BEST_F,beg=elapsed();int n0=stow.done;++stow.launches;++stow.calls;' if live else'')
 evt=evt.replace('END','stow.spent+=elapsed()-beg;stow.complete+=n0<stow.done;if(BEST_F>saved)stow.higher++,stow.lateWins+=frac>.8;' if live else'')
 sub(' double nextMerge=.625;', ' double nextMerge=.625,projectAt=(stow.mode&1048576?.62:.31);')
 mark='   if(mainPass&&shortlist&&frac>=nextMerge'
 sub(mark,evt+mark)
 return base
if __name__=='__main__':
 for k in [None,16896,16897,49664,1065472]:
  z=rescue(dunlin(),k);print('recovery',k,len(z))
  assert z.count('{')==z.count('}')and'BEGIN'not in z and ' END\n' not in z
  if k is None and 'inspect'not in os.environ:(b/'stowDeep.cpp').write_text(z)
