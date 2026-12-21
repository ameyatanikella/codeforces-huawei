exec(open('b8.py').read().rsplit('put()',1)[0])
rep(' int oldpos[505];double emaM=-1,anchor=0.;',''' ll burden[505];
 auto incident=[&](int i,int u){return PIN[u]*s.PO[i]-O[u]*s.PP[i];};
 int oldpos[505];double emaM=-1,anchor=0.;''')
rep('oldpos[s.p[i]]=i,hist[s.p[i]]=s.at(i+1);','burden[s.p[i]]=incident(i,s.p[i]),oldpos[s.p[i]]=i,hist[s.p[i]]=s.at(i+1);')
rep('    int movement=0,cap=max(1,int(spanM*N));','''    int movement=0,cap=max(1,int(spanM*N));
    double paid=0;const double limit=spanM*2./N;''')
pre('     int &p=oldpos[s.p[i]];movement+=min(cap,abs(p-i));p=i;', '''     int u=s.p[i];ll q=incident(i,u);
     paid+=min(limit,abs(double(q-burden[u]))*INV_B);
     burden[u]=q;''')
pre(' const double lose=2.4;', ' const double trade=atof(envs("TRADE","1"));')
rep('    double distance=double(movement)/max(1.,cap*goal);','''    double distance=double(movement)/max(1.,cap*goal);
    distance+=trade*(paid/(limit*max(.01,goal))-distance);''')
s=s.replace('"MIX",".35"','"MIX",".45"').replace('"DEC","1"','"DEC",".5"').replace('"SPAN",".06"','"SPAN",".04"')
put()
