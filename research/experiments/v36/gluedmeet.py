exec(open('join.py').read())
rep('    for(int k=m-best-2;k>=0;k--){auto a=partial[k][h].path;h=a.father;p[l+k]=s.p[l+a.job];}', '''    int fill=a-(pi[best+1]);
    fill=r-pi[best+1];
    for(int k=m-best-2;k>=0;k--){
     auto a=partial[k][h].path;h=a.father;
     auto &u=job[m-1-a.job];fill-=u.len;
     copy(s.p.begin()+u.at,s.p.begin()+u.to,p.begin()+fill);
    }''')
exec(open('compactgroups.py').read())
