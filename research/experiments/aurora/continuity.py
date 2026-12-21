# Preserve the same edge comparisons across both changes of orientation.
# A row is a Hamiltonian path with -1 after its final vertex. Inverting
# it twice gives the original row including its unpaired endpoint.
change('    mirror(s,win,shortlist);drift.at=0;drift.ema=-1;\n    high=-1e20;\n    for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1);','''    mirror(s,win,shortlist);
    high=-1e20;
    auto invert=[](auto row){
     int prev[505];fill_n(prev,N,-1);
     for(int i=0;i<N;i++)if(row[i]>=0)prev[row[i]]=i;
     copy_n(prev,N,row);
    };
    invert(hist);
    for(int k=0;k<min(tau,drift.at);k++)invert(drift.lag[k]);''')
