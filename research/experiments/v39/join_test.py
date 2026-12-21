"""Check complementary beam labels by independent full-route recomputation."""
from pathlib import Path
import sys,subprocess
D=Path(__file__).resolve().parent
B=Path('bin/v39_study').resolve()
p=Path(sys.argv[1]).read_text()
p=p.replace('struct Band{','''static long checks=0,collisions=0,events=0;
static double tangent(const State&,const vector<int>&);
struct Band{''')
key='       if(total>baseCost+high*unit+1e-12){'
assert p.count(key)==1
p=p.replace(key,'''       if((++events%29)==0||total>baseCost+high*unit+1e-12){
        // Trace each side independently, using the original positions
        // and the original order inside each piece.
        vector<int> left,right;
        int a=b;
        for(int i=h;i>=0;--i){
         auto y=memory[i][a];
         left.push_back(m-1-y.job);a=y.father;
        }
        reverse(left.begin(),left.end());
        a=j;
        for(int i=k;i>=0;--i){
         auto y=route[i][a];
         right.push_back(y.job);a=y.father;
        }
        left.insert(left.end(),right.begin(),right.end());
        vector<int> z(left);sort(z.begin(),z.end());
        assert(int(z.size())==m);
        if(unique(z.begin(),z.end())!=z.end())++collisions;
        else{
         vector<int> trial=s.p;
         int out=l;
         for(int i:left)for(int t=job[i].at;t<job[i].to;++t)trial.at(out++)=s.p.at(t);
         assert(out==r&&validOrder(trial));
         assert(abs(tangent(s,trial)-(total-baseCost))<2.e-11);
         ++checks;
        }
       }
'''+key)
(B/'joined.cpp').write_text(p)
subprocess.run(['g++','-std=c++23','-O1','-DPACKED_FIELDS','-DTESTING36','-DSOLVER="'+str(B/'joined.cpp')+'"','-fsanitize=address,undefined','-fno-sanitize-recover=all',D/'join_test.cpp','-o',B/'join_test'],check=True)
subprocess.run([B/'join_test'],check=True)

