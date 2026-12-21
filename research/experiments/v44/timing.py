from profile import b,base
from branch import counts
def timecode(s):
 s=counts(s)
 def sub(a,c):
    nonlocal s
    assert s.count(a)==1,a
    s=s.replace(a,c)
 sub('struct WindowPenalty{','''static bool active44;
static int channel44=0;
static long long ns44[18],counts44[18],traffic44[9][12],len44[2][12],work44[4][10];
static int phase44;
struct Watch44 {
 int id; long long start;
 static long long now(){return chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now()-T_START).count();}
 Watch44(int i):id(i),start(active44?now():0){}
 ~Watch44(){if(start){ns44[id]+=now()-start;++counts44[id];}}
};
struct WindowPenalty{''')
 sub('  if(freeAll)return 0;\n  const int a=m.a,b=m.b,c=m.c;', '''  Watch44 t44(4);
  if(freeAll)return 0;
  const int a=m.a,b=m.b,c=m.c;''')
 sub(' if(w.freeAll){applyMove(s,m);return;}',''' Watch44 t44(5);
 int L=m.c-m.a+1;len44[0][min(11,L/10)]++;len44[1][min(11,L/10)]+=L;
 if(w.freeAll){applyMove(s,m);return;}''')
 sub(' ++n44;',' ++n44;++work44[0][prevDepth-depth];')
 sub(' turn(s,w,m,v);room-=v*pressure;',' ++work44[1][prevDepth-depth];turn(s,w,m,v);room-=v*pressure;')
 sub('    turn(s,w,h,p);return true;', '    ++work44[2][prevDepth-depth];turn(s,w,h,p);return true;')
 sub('   if(rem+pressure*d<=bound)continue;', '   if(rem+pressure*d<=bound)continue;\n   ++work44[3][prevDepth-depth];')
 sub('  if((iters&255)==0){','  if((iters&255)==0){\n   active44=!(iter_dummy44);Watch44 t44(1);'.replace('iter_dummy44','(iters>>8)%31'))
 sub('  extension=recovery/invT;','  Watch44 total44(0);\n  extension=recovery/invT;')
 sub('  if(shortlist&&iters%GRate==0){','  { Watch44 propose44(2);\n  if(shortlist&&iters%GRate==0){channel44=3;++traffic44[3][0];')
 sub('   if(!((rng.s&7)?braid', '   channel44=4;++traffic44[4][0];if(!((rng.s&7)?braid')
 sub('    if(!fan(s,','    channel44=1;++traffic44[1][0];if(!fan(s,')
 sub('   }else if(!quick(s,rng,m))continue;','   }else{ channel44=2;++traffic44[2][0];if(!quick(s,rng,m))continue; }')
 sub('  }else if(!propose(s,rng,m,shortlist))continue;', '  }else{channel44=5;++traffic44[5][0];if(!propose(s,rng,m,shortlist))continue;} }\n  auto &freq44=traffic44[channel44];++freq44[1];')
 sub('     ++r44;if(chainStep','     ++freq44[2];Watch44 rescue44(3);++r44;if(chainStep')
 sub('      ++c44;++accepted;', '      ++freq44[3];++c44;++accepted;')
 sub('   if(d+coin+pressure*old<=0){rescue(0);continue;}','   if(d+coin+pressure*old<=0){++freq44[4];rescue(0);continue;}')
 sub('   if(diff==WindowPenalty::forbidden||reject(diff))continue;', '   if(diff==WindowPenalty::forbidden||reject(diff)){++freq44[5];continue;}')
 sub('   if(!m.type)turn(s,win,m,diff);', '   ++freq44[6];if(!m.type)turn(s,win,m,diff);')
 sub(' fprintf(stderr,"stats ',''' for(int k=0;k<6;k++)fprintf(stderr,"time %d %lld %lld\\n",k,ns44[k],counts44[k]);
 auto pr44=[](auto &arr,const char*name){for(auto &a:arr){fprintf(stderr,"%s",name);for(auto t:a)fprintf(stderr," %lld",t);fputc(10,stderr);}};
 pr44(traffic44,"prop");pr44(len44,"len");pr44(work44,"work");
 fprintf(stderr,"stats ''')
 return s
if __name__=='__main__':(b/'timed.cpp').write_text(timecode(base()))
