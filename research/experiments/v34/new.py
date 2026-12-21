exec(open('gls.py').read().rsplit("Path('gls.cpp')",1)[0])
edit('    if(variantM==3)w=-abs(w);','''    if(variantM==3)w=-abs(w);
    if(variantM>=4){
     int span=max(2,N/9),l=max(0,j-span),r=min(N,j+span);
     auto regret=[&](int u){
      double a=PIN[u]*(z.PO[j]-z.PO[l])-O[u]*(z.PP[j]-z.PP[l]);
      double b=O[u]*(z.PP[r]-z.PP[j])-PIN[u]*(z.PO[r]-z.PO[j]);
      return max(0.,max(a,b))*INV_B;
     };
     double gap=regret(x)+regret(y);
     if(variantM==4)w=.45*w+.6*min(scale,gap);
     if(variantM==5)w=tax[x][y]*.4;
     if(variantM==6)w=.6*min(scale,gap);
    }''')
pre(' auto closeWindows=[&](){',load('late'))
edit('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));\n'+load('late2').replace('-.002*s.E','-.002*(s.E-(debt?breakage(s)*.001:0))'))
pre('   // The widening gate controls work only.', '   coin+=allowance-share*coin;')
s=s.replace('envs("PART",".65")','envs("PART","0")').replace('envs("PEN",".06")','envs("PEN",".12")').replace('envs("MODE","0")','envs("MODE","4")')
Path('new.cpp').write_text(s)
