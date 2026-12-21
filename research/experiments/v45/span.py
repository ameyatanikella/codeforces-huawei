"""Fit a proposed rotation to the intact runs next to a broken historical link."""
from common import *
def make(s,cfg=None):
 def v(name,val):
  return str(cfg.get(name,val))if cfg else 'atoi(envs("RUN_'+name+'","'+str(val)+'"))'
 head='''// A proposed adjacency picks its own block boundaries. Take the
// contiguous edges still intact in that same sample on each side.
// No edge is imposed. Rotation scoring and legal checks are unchanged.
static const int spanRate=RATE,spanCap=CAP,spanMode=MODE;
static inline int runSpan(const State&s,int at,int slot,bool forward){
 int n=1;
 if(forward){
  while(n<spanCap&&at+n<N&&recent.next[s.p[at+n-1]][slot]==s.p[at+n])++n;
 }else{
  while(n<spanCap&&at-n>=0&&recent.next[s.p[at-n]][slot]==s.p[at-n+1])++n;
 }
 return n;
}
'''.replace('RATE',v('RATE',6)).replace('CAP',v('CAP',16)).replace('MODE',v('MODE',0))
 s=sub(s,'static int oldP=',head+'static int oldP=')
 for key,offset,mark,anchor,start in [('r','47',' int z=side?y+gap:x+1-gap;','y','x'),('a','46',' int mn=i<j?(side?j+1:0):j+1,mx=i<j?(side?N:i-1):i-1;','j','i-1')]:
  pos=' if(int('+('('+key+'>>47)&7' if key=='r' else key+'>>46&7')+')<oldP&&recent.count>=4){'
  s=sub(s,pos,' int slot=-1;\n'+pos)
  t=f'v=recent.next[u][(({key}>>56)*recent.count)>>8];'
  if key=='a':t='v=recent.next[u][(a>>56)*recent.count>>8];'
  s=sub(s,t,f'slot=(({key}>>56)*recent.count)>>8;v=recent.next[u][slot];')
  more=''' if(slot>=0&&int((KEY>>26)&7)<spanRate){
  int len=runSpan(s,side?ANCHOR:START,slot,side);
  if(spanMode==0||len>1)gap=len;
 }
'''.replace('KEY',key).replace('ANCHOR',anchor).replace('START',start)
  s=sub(s,mark,more+mark)
 return s
if __name__=='__main__':write('span',make(counts(base())))
