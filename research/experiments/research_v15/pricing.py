from pathlib import Path as P
s=P('solver_v14.cpp').read_text()
calc=P('coupled.inc').read_text().split(' vector<int> bestp')[0].replace('return 3;','return;')
new='''// Per-link scheduling cost guaranteed by the degree charging inequality.
static double toll[501][501];
static void makeToll(){
'''+calc+'''
 for(int a=0;a<N;a++)for(int b=0;b<N;b++) {
   int q=a*n+b;
   toll[a][b]=ok[q]?charge[q]*.25*INV_B:.005;
 }
}
static double tAt(int a,int b){return a<0||b<0?0.:toll[a][b];}
static double dt(const State&s,const Move&m){
 int i=m.a,j=m.c,u=s.at(i-1),x=s.p[i],y=s.p[j],v=s.at(j+1);
 if(m.type){
   int a=s.p[i+1],b=s.p[j-1];
   return tAt(u,y)+tAt(y,a)+tAt(b,x)+tAt(x,v)-tAt(u,x)-tAt(x,a)-tAt(b,y)-tAt(y,v);
 }
 int a=s.p[m.b-1],b=s.p[m.b];
 return tAt(u,b)+tAt(y,x)+tAt(a,v)-tAt(u,x)-tAt(y,v)-tAt(a,b);
}
'''
s=s.replace('static void anneal(',new+'\nstatic void anneal(')
s=s.replace('double pressure = 0.0, price = 1.0;', '''double pressure = 0.0, price = 1.0, bias=0.;
    int method=atoi(envs("ARM","1"));''')
key='if (mainPass) price = 1.0 + extra * max(0.0, 1.0 - 1.4 * frac);'
s=s.replace(key,'''if(mainPass){
         double fade=max(0.,1.-1.4*frac);
         price=1.+extra*fade;
         if(method==1){bias=price*.6*fade;price-=bias;}
         if(method==2)bias=3.*fade;
         if(method==3){bias=extra*fade;price=1.;}
        }''')
s=s.replace('double d = deltaF(s, m, 1, price);\n\t\tif (soft)', '''double d = deltaF(s, m, 1, price);
        if(bias!=0.)d-=bias*dt(s,m);
        if (soft)''')
assert 'bias*dt' in s
s=s.replace('anneal(cur, rng, TL * 0.865, 0.7);','''if(N>=100&&M<3*N&&cur.cost<=B)makeToll();
            anneal(cur, rng, TL * 0.865, 0.7);''')
k=s.index('#if defined(_WIN32)');j=s.index('struct RNG {',k)
s=s[:k]+'''static double elapsed(){ return double(clock()-CPU_START)/CLOCKS_PER_SEC; }
'''+s[j:]
P('price.cpp').write_text(s)
