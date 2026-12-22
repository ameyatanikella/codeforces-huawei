from pack2 import *
from replaylink import data
from forkpolicy import labels,compare
from verifyfan import withfan
def tutor(mode,more=False):
 z=compare()
 # Remove instrumentation and select one fitted continuation rule.
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,b)
 sub('  tutor.mode=atoi(envs("STUDY","0"));')
 sub(',++tutor.calls;',';')
 sub('      ++tutor.won;')
 sub('++tutor.cachehits;')
 sub('   ++tutor.votes;')
 sub('++tutor.swaps;')
 z=cut(z,'fprintf(stderr,"tutor ',' purse.reset();closeWindows();')
 z=cut(z,' int mode=0;\n long votes=',' bool seen(const State')
 if mode&1:
  sub('depth&&(tutor.mode&1)&&tutor.seen','depth&&tutor.seen')
 else:
  z=cut(z,'    if(depth&&(tutor.mode&1)','    // Pass the uncredited')
 q=mode//2-1
 if mode==1:
  z=cut(z,'// Compute only after a viable alternate','struct Tutor{')
  z=cut(z,' double score(const Prediction','} tutor;')
  z=cut(z,'  if(more.b&&backup.b&&branch&&tutor.mode>1)','  if(more.b){')
 elif mode==2:
  z=cut(z,'// Compute only after a viable alternate','struct Tutor{')
  z=cut(z,' double score(const Prediction','} tutor;')
  z=cut(z,'  if(more.b&&backup.b&&branch&&tutor.mode>1)','    swap(more,backup);','''  if(more.b&&backup.b&&branch&&tutor.seen(s,more,remain)&&!tutor.seen(s,backup,credit)){
   {
''')
 else:
  assert q>0
  coeff=labels()[(q-1)%5]
  z=cut(z,'  static const float matrix[5][44]=','  float total=0;','  static const float weights[44]={'+','.join(str(x)for x in coeff)+'};\n')
  sub('const Prediction&p,int method','const Prediction&p')
  sub('p.f[j]*matrix[method][j]','p.f[j]*weights[j]')
  z=cut(z,'  if(more.b&&backup.b&&branch&&tutor.mode>1)','    Prediction x,y;', '''  if(more.b&&backup.b&&branch){
    Prediction x,y;
'''.replace('    Prediction x,y;\n',''))
  z=cut(z,'    double d=tutor.score(y,','   if(choose){','    bool choose=tutor.score(y)-tutor.score(x)>'+('.62' if q>5 else '0.')+';\n')
  if not(mode&1):z=cut(z,' bool seen(const State',' double score(const Prediction')
 if more:z=withfan(z)
 assert not any(x in z for x in ['STUDY','abort();','tutor.mode','fprintf(stderr'])
 assert z.count('{')==z.count('}')
 return z
def confirm(x,folder='lktselect',groups=(7,8)):
 tags=[]
 for label,index,seed,tl in zip(('b','c'),groups,(2291541,2305629),(3.08,3.62)):
  tag=folder+'_'+label
  trial(tag,'balance'+str(index),0,list(x)+['judge403035776','pathlk15'],tl,seed)
  tags.append(tag);report(tags,list(x)+['pathlk15']);data(tags,list(x))
