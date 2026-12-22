#!/usr/bin/env python3
"""mkwide.py fast2.cpp OUT : score all repair candidates first, then take them best first. Options from the environment (WIDE="g=4,b=1")."""
import sys
s=open(sys.argv[1]).read()
def r(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:90],s.count(a));s=s.replace(a,b)
r('static bool chainStep(','''static double wopt(const char*k,double d){const char*e=getenv("WIDE");if(!e)return d;string t=string(",")+e;auto i=t.find(string(",")+k+"=");return i==string::npos?d:atof(t.c_str()+i+strlen(k)+2);}
static const int WG=wopt("g",0),WB=wopt("b",0),WL=wopt("l",0),WT=wopt("t",1);static const double WC=wopt("c",1);
static bool chainStep(''')
r('alignas(32) static int ci[136],cj[136],ck[136];','alignas(32) static int ci[520],cj[520],ck[520];')
r('''   for(int t=0,z=0,gap=1;t<trials;t+=2){
    int i=pi[z],j=pj[z];''','''   if(WG)for(int z=0;z<span;z++){
    // consecutive third cuts on both sides of the pair
    int i=pi[z],j=pj[z];if(i<0)continue;
    const int a=min(i,j),b=max(i,j);
    auto put=[&](int k){ci[ns]=i;cj[ns]=j;ck[ns++]=k;};
    if(i>j){int e=min(a+WG,b-1);for(int k=a+1;k<=e;k++)put(k);for(int k=max(e+1,b-WG);k<b;k++)put(k);}
    else{for(int k=max(0,a-WG);k<a;k++)put(k);for(int k=b+1;k<=min(N,b+WG);k++)put(k);}
    // third cuts that also create a listed link at the other loose end
    const int x=j?P[j-1]:N,y=i<N?P[i]:N;
    auto good=[&](int k){return k!=a&&k!=b&&(i>j?k>a&&k<b:k<a||k>b);};
    if(WL&&x<N)for(int q=0;q<min(PREFN[x],WL);q++){int k=Q[PREF[x*24+q]&65535];if(good(k))put(k);}
    if(WL&&y<N)for(int q=0;q<min(nr[y],WL);q++){int k=Q[invQ[y][q]]+1;if(good(k))put(k);}
   }
   else for(int t=0,z=0,gap=1;t<trials;t+=2){
    int i=pi[z],j=pj[z];''')
r('''  for(int t=0;t<ns;t+=8){
   const VI I=''','''  alignas(32) static float up[520],raw[520];
  const float cap=ceiling,wr=weightR;
  auto spare=[&](VI x,VI y,VI e)AL{
   // price of the two ends minus the value of the link
   VF q=(VF)gather4(relief.rs,x)+(VF)gather4(relief.bd,y)-cvt(e&M)*sf+cvt((VI)((VU)e>>19))*2e-6f;
   return (x==N)|(y==N)?(VF){}:q;
  };
  if(WB)for(int u=0;u<=N;u++)relief.rs[u]=u<N?res[u]:0,relief.bd[u]=u<N?bid[u]:0;
  for(int t=0;t<ns;t+=8){
   if(WB)*(VF*)(up+t)=*(VF*)(raw+t)=(VF){}-1e9f;
   const VI I=''')
r('float rf[506],bf[506];','float rf[506],bf[506],rs[506],bd[506];')
r('''   ok&=rem>low;
   for(unsigned f=lanes(ok);f;f&=f-1){
   const int q=t+__builtin_ctz(f),i=ci[q]''','''   ok&=rem>low;
   if(WB){
    VF o1=spare(x1,y2,f1),o2=spare(x2,y3,f2),o3=spare(x3,y1,f3);
    o1=o1>o2?o1:o2;o1=o1>o3?o1:o3;o1*=wr;o1=o1<cap?o1:(VF){}+cap;
    *(VF*)(raw+t)=ok?rem:(VF){}-1e9f;*(VF*)(up+t)=ok?rem+o1:(VF){}-1e9f;
    continue;
   }
   for(unsigned f=lanes(ok);f;f&=f-1){
   const int q=t+__builtin_ctz(f);
   int z=judge(q);if(z)return z>1;
   }
  }
  if(WB){
   // improving exchanges first, best first; then continuations by credited value
   for(int pass=0;pass<2;pass++)for(;;){
    float*val=pass?up:raw;
    int q=0;for(int t=1;t<ns;t++)if(val[t]>val[q])q=t;
    if(!ns||val[q]<=(pass?float(branch?second:best):0.f))break;
    raw[q]=up[q]=-1e9f;
    int z=judge(q);if(z)return z>1;
   }
  }
#if 0
   const int q=0,i=ci[q]''')
# turn the exact test into a function of the candidate number: 0 go on, 2 done
i=s.index('#if 0\n   const int q=0,i=ci[q]');j=s.index('  if(more.b){\n   Reply::Trial way');blk=s[i:j];s=s[:i]+s[j:]
blk=blk.replace('#if 0\n   const int q=0,i=ci[q]','  auto judge=[&](int q)->int{\n   const int i=ci[q]')
assert blk.rstrip().endswith('}\n  }\n  }'),blk[-60:]
blk=blk.rstrip()[:-len('}\n  }\n  }')]+'}\n   return 0;\n  };\n'
import re
blk=re.sub(r'\bcontinue;','return 0;',blk);blk=blk.replace('return true;','return 2;')
k=s.index('  alignas(32) static float up[520],raw[520];');s=s[:k]+blk+s[k:]
open(sys.argv[2],'w').write(s)
