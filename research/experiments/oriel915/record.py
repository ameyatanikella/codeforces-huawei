from build import *
z=one(read('kagu'),'    double tm=elapsed();','''    double tm=elapsed();
    double initF=BEST_F;
    fprintf(stderr,"start %d %.7f %.10f %d\\n",net.n,tm,BEST_F,(int)mirrored);
    auto rowout=[&](auto row){for(int i=0;i<N;i++)fprintf(stderr,"%d%c",row[mirrored?N-1-i:i]+1,i+1==N?'\\n':' ');};
    rowout(cur.p);
    for(int i=net.n-1;i>=0;i-=16)rowout(net.p[i]);
''')
z=one(z,'    buildNetEdges();','    fprintf(stderr,"net %.7f %.10f\\n",elapsed(),BEST_F-initF);buildNetEdges();')
z=one(z,'    if(net.n&&BEST_F>preBF','    fprintf(stderr,"band %.7f %.10f\\n",elapsed(),BEST_F-initF);if(net.n&&BEST_F>preBF')
z=one(z,' string buf;',' fprintf(stderr,"final %.7f %.10f\\n",elapsed(),BEST_F);string buf;')
build('record',z)
