from build import *
z=change(base(),'static bool chainStep','static long long cn[40];static double extTime;\nstatic bool chainStep')
for a,r in [
('if(depth==prevDepth)retried=false;','cn[0]++;if(depth==prevDepth)retried=false;'),
(' int old=w.before(m);\n oldKey',' cn[1]++; int old=w.before(m);\n oldKey'),
('turn(s,w,m,v);room-=','cn[2]++;turn(s,w,m,v);room-='),
('   uint32_t A=one','   cn[3]++;uint32_t A=one'),
('int p=w.delta(s,h,d,','cn[4]++;int p=w.delta(s,h,d,'),
('double val=room+deltaF','cn[5]++;double val=room+deltaF'),
('turn(s,w,h,p);return true;', 'cn[6]++;cn[8+prevDepth-depth]++;turn(s,w,h,p);return true;'),
('if(more.b){','if(more.b){cn[7]++;'),
('if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','cn[25]++;double ts=elapsed();bool hit=chainStep(s,win,m,d+coin,price,pressure,prevDepth);extTime+=elapsed()-ts;if(hit){'),
('double frac=(t-start)*invDur;fraction=frac;', '''double frac=(t-start)*invDur;fraction=frac;
   static double next=.2;
   if(frac>=next){
    fprintf(stderr,"%.1f %.2f %.2f %ld %ld %.3f %.3f %.4f %.4f ",frac,t,extTime,iters,accepted,1000/invT,adj,100*exp(s.F())/U,100*exp(BEST_F)/U);
    for(int k=0;k<26;k++)fprintf(stderr,"%lld ",cn[k]);
    fprintf(stderr,"\\n");next+=.1999;
   }''')]:z=change(z,a,r)
build('prof',z)
