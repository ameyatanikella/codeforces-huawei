import sys,shutil,subprocess as sp
from pathlib import Path
sys.path.insert(0,'research/experiments/sparrow')
from light import squeeze,b
d=Path('research/experiments/915_throughput')
s=(d/'base.cpp').read_text()
gen='''static void synth(){
 uint64_t z=77;auto u=[&](){z^=z<<13;z^=z>>7;z^=z<<17;return double(z>>11)/9007199254740992.;};
 int n=497;string t;char q[64];
 vector<int>h(n);for(int i=0;i<n;i++)h[i]=i;
 for(int i=n-1;i>0;i--)swap(h[i],h[int(u()*(i+1))]);
 vector<ll>x(n),y(n),w(n);ll c=0,k=1000;
 for(int i=0;i<n;i++)x[i]=1+u()*3000,y[i]=1+u()*200,w[i]=1+u()*200;
 for(int a:h)c+=y[a]*k+w[a]*x[a],k+=x[a];
 snprintf(q,64,"%d 1000 %lld\\n",n,c*2);t+=q;
 for(int i=0;i<n;i++){snprintf(q,64,"%.3f %lld %lld %lld\\n",u()*100,x[i],y[i],w[i]);t+=q;}
 for(int i=0;i<n*n;i++){double a=u();snprintf(q,64,"%.3f ",i%(n+1)?a*a*99:0.);t+=q;}
 for(int i=0;i<n*n;i++){snprintf(q,64,"%.3f ",i%(n+1)?u():0.);t+=q;}
 snprintf(q,64,"%d\\n",n);t+=q;
 for(int e=0;e<n;e++){int i=u()*n,j=u()*n;if(i==j)j=(i+1)%n;if(i>j)swap(i,j);snprintf(q,64,"%d %d\\n",h[i]+1,h[j]+1);t+=q;}
 vector<int>l(n),r(n);
 for(int i=0;i<n;i++)l[h[i]]=max(1.,i+1-u()*n*.45),r[h[i]]=min(1.*n,i+1+u()*n*.45);
 for(int i=0;i<n;i++){snprintf(q,64,"%d %d\\n",l[i],r[i]);t+=q;}
 IN.assign(t.begin(),t.end());IN.push_back(0);IP=0;
}
'''
s=s.replace('int main(){',gen+'int main(){\n synth();').replace(' readAll();\n','')
assert 'readAll();' not in s.split('int main')[1]
s=s.replace('T_START=chrono::steady_clock::now();\n','T_START=chrono::steady_clock::now();\n',1)
a='purse.reset();closeWindows();\n offerBest(s);\n BADN=0;'
assert s.count(a)==1
s=s.replace(a,a+'\n printf("it %ld ac %ld t %.3f cpu %.3f F %.6f\\n",iters,accepted,elapsed(),double(clock()-CPU_START)/CLOCKS_PER_SEC,BEST_F);')
i=s.index(' string buf;\n');s=s[:i]+' printf("end %.3f F %.6f\\n",elapsed(),scoreF(out));return 0;\n}\n'
(d/'probe.cpp').write_text(s)
try:(b/'ttprobe.cpp').unlink()
except FileNotFoundError:pass
squeeze('ttprobe',s,618,65980)
shutil.copyfile(b/'ttprobe_min.cpp',d/'probe_min.cpp')
