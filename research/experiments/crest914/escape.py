from pathlib import Path
s=Path('research/sources/former_names/solver_soundings.cpp').read_text()
s=s.replace(' double reflect=.45;', ''' double reflect=.45;
 const int arm=atoi(envs("MODE","1"));
 const double span=arm==1?.035:arm==2?.075:arm==3?.055:.045;
 double shift=.45,stop=.0;
 int kcount=0;''')
a=s.index('   if(soft&&!altered&&frac>=wave')
b=s.index('   if(soft&&frac>=reflect',a)
s=s[:a]+'''   // Penalize recently overused alternatives, scaled by the amount
   // of competition for each endpoint. Retire penalties before scoring.
   if(soft&&!altered&&frac>=shift&&frac<.93&&frac+.008<reflect&&frac+.007<nextMerge){
    double time=max(.0,(frac-.45)*2);
    wake=frac+span*.3;shift=frac+span;
    int want=max(3,int(N*(arm==3?.032:.082)));
    int count=0;
    static double keys[505];int row[505];
    for(int k=1;k<N;k++){
     int a=s.p[k-1],b=s.p[k];
     if(trust[a]<6)continue;
     double loss=(res[a]+bid[b]-sv(a,b)*s.invQG+.002*rv(a,b))/scal;
     double tax0=clamp(double(tax[a][b])/scal,0.,1.);
     double rank=loss+.3*tax0+.33*trust[a]/16.;
     keys[k]=rank+shock[pivotRng.next()&65535]*.27;
     row[count++]=k;
    }
    if(want<count)nth_element(row,row+want,row+count,[&](int a,int b){return keys[a]>keys[b];});
    for(int i=0;i<min(want,count);i++){
     int k=row[i],a=s.p[k-1],b=s.p[k];
     int amount=clamp(int((arm==4?.22:.105)*scal*5e5+1.25e6/invT),40,540);
     pairA[np]=a;pairB[np]=b;paid[np++]=amount;
     SR[a*N+b]+=unsigned(amount)<<17;
     junction[a][b]+=unsigned(amount)<<19;
    }
    altered=true;fullGEi(s.p,s.Gi,s.Ei);s.syncGE();
   }
''' +s[b:]
s=s.replace('double wave=.34,wake=0;', 'double wake=0;').replace('double shift=.45,stop=.0;','double shift=.365;').replace(' int kcount=0;', '').replace('    double time=max(.0,(frac-.45)*2);','')
Path('bin/crest914/escape.cpp').write_text(s)
