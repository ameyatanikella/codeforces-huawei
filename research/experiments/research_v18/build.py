from pathlib import Path
s=Path('../solver_v17.cpp').read_text()
s=s.replace('double control = 1.0;', '''double control = 1.0;
    double low=atof(envs("L","0.45")), amt=atof(envs("A","0.7")), limit=atof(envs("T","0.75"));
    static float penalty[505*505];
    double edgeScale=100*s.invQG+.002;
    for(int i=0;i<N;i++)for(int j=0;j<N;j++){
        double val=sv(i,j)*s.invQG-.002*rv(i,j);
        penalty[i*N+j]=max(0., low*edgeScale-.002-val);
    }
    auto pen=[&](int x,int y){return x<0||y<0?0.:double(penalty[x*N+y]);};
    double weight=0;''').replace('double u = frac / 0.85;', '''weight=amt*clamp(2.0-2.0*frac/limit,0.,1.);
                double u = frac / 0.85;''').replace('double d = deltaF(s, m, 1, price);','''double d = deltaF(s, m, 1, price);
        if(soft&&weight&&m.type==0){
            int a=s.at(m.a-1),b=s.p[m.a],c=s.p[m.b-1],e=s.p[m.b],f=s.p[m.c],g=s.at(m.c+1);
            d+=weight*(pen(a,e)+pen(f,b)+pen(c,g)-pen(a,b)-pen(c,e)-pen(f,g));
        }''')
Path('clip.cpp').write_text(s)
