from build import *
s=(d/'nearest.cpp').read_text()
def adapt(code):
 return s.replace(' double nextMerge=.625;',' double nextMerge=.625;\n int focus=0;').replace('   oldP=3+(frac<.45?-1:1)*1;', '   oldP=clamp(3+(frac<.45?-1:1)+focus,1,6);').replace('     ratio*=flow.response;','''     ratio*=flow.response;
     if(frac>.18&&frac<.92&&recent.count==16&&!BEST.p.empty()){
      int novel=0,apart=0;
      for(int i=1;i<N;i++){
       int a=s.p[i-1],b=s.p[i];
       if(BEST.at(BEST.pos[a]+1)==b)continue;
       apart++;
       int j=0;while(j<16&&recent.next[a][j]!=b)j++;
       novel+=j==16;
      }
      POLICY
     }else focus=0;'''.replace('POLICY',code))
v={'elastic':adapt('focus=apart<.12*N?-2:apart>.38*N?1:0;'),
 'loop':adapt('focus=novel*4<apart?-2:novel*2>apart?1:0;'),
 'escape':adapt('if(apart<.15*N&&novel<.04*N)ratio*=.76;'),
 'returning':adapt('focus=apart<.15*N?2:apart>.45*N?-1:0;')}
compile_cases(v,sys.argv[1:])
