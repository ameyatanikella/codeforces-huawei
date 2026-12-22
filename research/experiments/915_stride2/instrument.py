from pathlib import Path

d=Path(__file__).parent
s=Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
p=s.index('static bool chainStep(')
q=s.index('// Track connections',p)
f=s[p:q]
records={
' if(depth==prevDepth)retried=false,extraSteps=8;':' calls++;\n Scope sample(depth==prevDepth);',
' if(cell.when&&cell.key==index&&tide.at-cell.when<1024&&room<=cell.room+.024*scal)return false;':'',
' int old=w.before(m);':' entered++;',
' if(v==w.forbidden)return false;':'',
' turn(s,w,m,v);room-=v*pressure;':' rotations++;',
'    if(k==a||k==b)continue;':' proposed++;',
'    int xk=k?s.p[k-1]:N,yk=k<N?s.p[k]:N;':' edgePassed++;',
'   if(rem+pressure*d<=bound)continue;':'',
'   int p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});':' windowCalls++;\n   overBudget+=s.cost+h.dC>B&&h.dC>0;',
'   if(p==w.forbidden||rem<=pressure*p+bound)continue;':'',
'   double val=room+deltaF(s,h,1,price)+bonus;':' windowPassed++;',
'   if(gain>0){':' positive++;',
'    if(tide.avoid(s,h,gain)||!precedenceBlock(s,h))continue;':'',
'    reply.write(trial);turn(s,w,h,p);return true;':' closures++;',
'  if(more.b){':' continueCalls++;',
'  if(backup.b&&!retried){':' backups++;',
}
for marker, add in records.items():
    if not add:continue
    assert f.count(marker)==1,marker
    f=f.replace(marker,add+'\n'+marker)
h="""static uint64_t calls,entered,rotations,proposed,edgePassed,windowCalls,overBudget,windowPassed,positive,closures,continueCalls,backups;
struct Scope {
 static inline uint64_t roots=0,timed=0,ns=0;
 chrono::steady_clock::time_point begin;
 bool sample;
 explicit Scope(bool root):sample(root&&((++roots&255)==7)){
  if(sample)begin=chrono::steady_clock::now();
 }
 ~Scope(){
  if(sample)++timed,ns+=chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now()-begin).count();
 }
};
"""
s=s[:p]+h+f+s[q:]
s=s.replace(' fputs(buf.c_str(),stdout);', ''' fputs(buf.c_str(),stdout);
 fprintf(stderr,"root %llu timed %llu ns %llu calls %llu entered %llu rotations %llu proposed %llu arc %llu win %llu over %llu pass %llu positive %llu closes %llu deeper %llu backup %llu\\n",
 (unsigned long long)Scope::roots,(unsigned long long)Scope::timed,(unsigned long long)Scope::ns,
 (unsigned long long)calls,(unsigned long long)entered,(unsigned long long)rotations,(unsigned long long)proposed,
 (unsigned long long)edgePassed,(unsigned long long)windowCalls,(unsigned long long)overBudget,
 (unsigned long long)windowPassed,(unsigned long long)positive,(unsigned long long)closures,
 (unsigned long long)continueCalls,(unsigned long long)backups);''')
(d/'probe.cpp').write_text(s)
