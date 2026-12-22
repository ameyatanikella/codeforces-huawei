"""Use the local scorer verbatim apart from its dense decimal matrix reader.
Check against the reference before using a faster reader in screening runs.
"""
from bench import *
def create():
 src=Path('scorer/local_scorer.cpp').read_text()
 start=src.index('    for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) in >> gain')
 stop=src.index('    int m;',start)
 z='#include <cstdlib>\n#include <iterator>\n'+src[:start]+'''
    {
        // Reading the dense matrices as a single block avoids half a million
        // calls to the number locale. The remaining fields retain iostream IO.
        auto pos = in.tellg();
        in.seekg(0, std::ios::end);
        size_t bytes = size_t(in.tellg() - pos);
        std::string data(bytes, ' ');
        in.seekg(pos);
        in.read(data.data(), bytes);
        if (!in) return 2;
        char *ptr = data.data();
        auto decimal = [&]() -> long double {
            while (*ptr && *ptr <= ' ') ++ptr;
            char *from = ptr;
            unsigned v = 0, scale = 1;
            while (*ptr >= '0' && *ptr <= '9') v = v*10 + (*ptr++ - '0');
            if (*ptr == '.') {
                ++ptr;
                while (*ptr >= '0' && *ptr <= '9') {
                    v = v*10 + (*ptr++ - '0');
                    scale *= 10;
                }
            }
            if (ptr == from || *ptr > ' ' || ptr - from > 7) {
                char *end = nullptr;
                long double value = std::strtold(from, &end);
                if (!end || end <= from) std::exit(2);
                ptr = end;
                return value;
            }
            return static_cast<long double>(v) / scale;
        };
        for (auto &table : {&gain, &risk})
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= n; ++j) (*table)[i][j] = decimal();
        in.seekg(pos + std::streamoff(ptr - data.data()));
        if (!in) return 2;
    }
'''+src[stop:]
 path=B/'scorer_read.cpp';path.write_text(z)
 sp.run(['g++-16','-std=c++23','-O3','-Wall','-Wextra',path,'-o',B/'scorer_read'],check=True)
def check(job):
 p,o=job
 r=[]
 for name in ['scorer','scorer_read']:
  t=time.perf_counter()
  q=sp.run([B/name,p,o],capture_output=True)
  r.append((q.returncode,q.stdout,time.perf_counter()-t))
 if r[0][:2]!=r[1][:2]:raise RuntimeError((p,o,r))
 return [f[-1]for f in r]
def test():
 rng=random.Random(67231);jobs=[]
 for tag in ['intro','hold1','hold2','hold3','memory1','islands1','guard3','policy1']:
  t=list(csv.DictReader((D/(tag+'.csv')).open()))
  for r in rng.sample(t,40):
   k=r['case'];p=next(d/(k+'.in')for d in dirs if (d/(k+'.in')).exists())
   jobs.append((p,B/tag/(k.replace('/','-')+'_'+r['arm']+'.out')))
 for i,wrong in enumerate(['', 'nan','0 1','3 3 5 1 0 7','1.41e99']):
  path=B/('wrong'+str(i)+'.test');path.write_text(wrong)
  jobs.append((jobs[i][0],path))
 with ThreadPoolExecutor(7) as pool:q=list(pool.map(check,jobs))
 print(len(q),'identical results, mean times',list(map(st.mean,zip(*q))),flush=True)
if __name__=='__main__':create();test()
