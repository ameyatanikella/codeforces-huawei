from pathlib import Path
from cpu import build
s=Path('../solver_v17.cpp').read_text()
s=s.replace('int dGi = 0, dEi = 0;', 'int dGi = 0, dEi = 0, dh = 0;')
s=s.replace(' >> 17)', ' >> 17 & 1023)').replace('v >> 17;', '(v >> 17) & 1023;')
s=s.replace('ll OA = s.PO[b]','''m.dh=int((n1>>27)+(n2>>27)+(n3>>27))-int((o1>>27)+(o2>>27)+(o3>>27));
    ll OA = s.PO[b]''',1)
s=s.replace('for (int i = 0; i < N; ++i) next[s.p[i]][slot] = s.at(i + 1);','''for (int i = 0; i < N; ++i){
            int a=s.p[i],v=s.at(i+1);
            if(count==16 && next[a][slot]>=0) SR[a*N+next[a][slot]]-=1u<<27;
            next[a][slot]=v;
            if(v>=0)SR[a*N+v]+=1u<<27;
        }''')
s=s.replace('double control = 1.0;', '''double control = 1.0, coeff=atof(envs("K","1.0")), hist=0;''').replace('double u = frac / 0.85;', '''hist=coeff/invT/16.*min(1.,(1.-frac)*4.);
                double u = frac / 0.85;''').replace('double d = deltaF(s, m, 1, price);','''double d = deltaF(s, m, 1, price);
        if(!m.type) d+=hist*m.dh;''')
build(s,'memory')
