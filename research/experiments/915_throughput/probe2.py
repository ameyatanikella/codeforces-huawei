import subprocess as sp
d='research/experiments/915_throughput/'
s=open('versions/compact/memo915crowd.cpp').read()
gen=r'''
#undef S
#undef U
#undef I
#undef Y
#undef G
#undef H
#undef C
#undef X
#undef R
#undef J
#undef L
#undef E
#undef W
#undef D
#undef Z
#undef A
#undef Q
#undef O
#undef T
#undef P
#undef V
#undef F
#undef K
static void synth(){
 uint64_t z=77;auto u=[&](){z^=z<<13;z^=z>>7;z^=z<<17;return double(z>>11)/9007199254740992.;};
 int n=497;string t;char q[64];
 vector<int>h(n);for(int i=0;i<n;i++)h[i]=i;
 for(int i=n-1;i>0;i--)swap(h[i],h[int(u()*(i+1))]);
 vector<ll>x(n),y(n),w(n);ll c=0,k=1000;
 for(int i=0;i<n;i++)x[i]=1+u()*3000,y[i]=1+u()*200,w[i]=1+u()*200;
 for(int a:h)c+=y[a]*k+w[a]*x[a],k+=x[a];
 snprintf(q,64,"%d 1000 %lld\n",n,c*2);t+=q;
 for(int i=0;i<n;i++){snprintf(q,64,"%.3f %lld %lld %lld\n",u()*100,x[i],y[i],w[i]);t+=q;}
 for(int i=0;i<n*n;i++){double a=u();snprintf(q,64,"%.3f ",i%(n+1)?a*a*99:0.);t+=q;}
 for(int i=0;i<n*n;i++){snprintf(q,64,"%.3f ",i%(n+1)?u():0.);t+=q;}
 snprintf(q,64,"%d\n",n);t+=q;
 for(int e=0;e<n;e++){int i=u()*n,j=u()*n;if(i==j)j=(i+1)%n;if(i>j)swap(i,j);snprintf(q,64,"%d %d\n",h[i]+1,h[j]+1);t+=q;}
 vector<int>l(n),r(n);
 for(int i=0;i<n;i++)l[h[i]]=max(1.,i+1-u()*n*.45),r[h[i]]=min(1.*n,i+1+u()*n*.45);
 for(int i=0;i<n;i++){snprintf(q,64,"%d %d\n",l[i],r[i]);t+=q;}
 IN.assign(t.begin(),t.end());IN.push_back(0);IP=0;
}
'''
# report after the anneal
a='kx();qn(s);xx=0;}'
assert s.count(a)==1
s=s.replace(a,a[:-1]+'if(PR)printf("it %ld ac %ld el %.3f cpu %.3f\\n",(long)zh,(long)zu,Zq,double(clock()-CPU_START)/CLOCKS_PER_SEC);}')
s=s.replace('Zq elapsed()\n','Zq elapsed()\n',1)
s=s.replace('static bool CPU_BUDGET=false;','static bool CPU_BUDGET=false,PR=true;')
i=s.index('string buf;')
s=s[:i]+'printf("end %.3f F %.6f\\n",elapsed(),xo);return 0;}\n'
# split main out so the generator can precede it without macros
j=s.rindex('main(')
k=s.rfind('}',0,j)+1
head,mainp=s[:k],s[k:]
saved=[l for l in s.split('\n') if l.startswith('#define ') and len(l.split()[1].split('(')[0])==1]
s=head+gen+'\n'.join(saved)+'\n'+mainp
assert s.count('dk();')==1
s=s.replace('dk();','synth();T_START=chrono::steady_clock::now();CPU_START=clock();')
open(d+'probe_judge.cpp','w').write(s)
print(len(s)+s.count('\n'))
