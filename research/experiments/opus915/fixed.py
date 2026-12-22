"""fixed.py SRC OUT TICK : fixed-work build. elapsed() advances TICK per call; reads enc.py instances; prints wall time, F and order hash."""
import sys
from pathlib import Path
src,out,tick=sys.argv[1:4];s=Path(src).read_text()
i=s.index('#if defined(_WIN32) || defined(MOCK_WIN)')
s=s[:i]+'static double FT=0;static double elapsed(){return FT+=%s;}static double wallT(){return chrono::duration<double>(chrono::steady_clock::now()-T_START).count();}\n'%tick+s[s.index('struct RNG{'):]
a=s.index(' for(size_t i=0;i<(size_t)N*N;i++)SR[i]=min(readMilli(),100000u);');b=s.index(' int M=(int)readInt();',a)
s=s[:a]+''' if(getenv("RAWIN")){for(size_t i=0;i<(size_t)N*N;i++)SR[i]=min(readMilli(),100000u);for(size_t i=0;i<(size_t)N*N;i++)SR[i]|=min(readMilli(),1000u)<<17;}
 else{skipWs();for(size_t i=0;i<(size_t)N*N;i++){uint32_t h=(uint32_t(i)+77)*2654435761u;h^=h>>15;h*=0x85ebca6bu;h^=h>>13;SR[i]=(unsigned(IN[IP++]-35)*1111+h%1111)|((h>>16)%1001<<17);}}
'''+s[b:]
a=s.index(' const vector<int>&out=(!BEST.p');
s=s[:a]+' unsigned hs=0;for(int x:BEST.p)hs=hs*1000003u+x;printf("%.3f s F %.9f h %u acc %d\\n",wallT(),BEST_F,hs,tide.at);\n'+s[a:]
s=s.replace(' fputs(buf.c_str(),stdout);',' if(getenv("RAWIN"))fputs(buf.c_str(),stdout);')
if len(sys.argv)>4: # judge flavour: no raw input, no route output
 s=s.replace('if(getenv("RAWIN")){for(size_t i=0;i<(size_t)N*N;i++)SR[i]=min(readMilli(),100000u);for(size_t i=0;i<(size_t)N*N;i++)SR[i]|=min(readMilli(),1000u)<<17;}\n else{','{')
 a=s.index(' const vector<int>&out=(!BEST.p');s=s[:a]+' return 0;\n}\n'
 a=s.index('static uint32_t readMilli(){');b=s.index('static double readReal(){');s=s[:a]+s[b:]
 a=s.index('static void budgetPhase(');b=s.index('struct WindowPenalty{');s=s[:a]+s[b:]
 a=s.index('static void polish(State&s,double deadline){');b=s.index('static void considerRoute(');s=s[:a]+'static void polish(State&s,double){offerBest(s);}\n'+s[b:]
 s=s.replace('if(N>=12&&!build(cur,TL*.5))for(;cur.cost>B&&elapsed()<TL*.9;){State a=cur;budgetPhase(a,rng,min(TL*.96,elapsed()+TL*.065));if(a.cost<cur.cost)cur=a;}','build(cur,TL*.5);')
Path(out).write_text(s)
