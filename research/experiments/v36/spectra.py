exec(open("reach.py").read())
exec(Path('track.py').read_text())
rep('int size=1180,follow=0;', 'int size=1960,follow=0;')
rep('double start=0.283,next=start;', 'double start=.006,next=start;')
rep('for(int j=0;j<r;j++)for(int k=0;k<N;k++){','for(int j=0;j<r;j++)for(int k=0;k<N;k++){')
rep('    if(net.n)net.solve(cur,min(TL*.945,tm+TL*.028));','''    if(net.n)net.solve(cur,min(TL*.945,tm+TL*.05));
    if(getenv("ARCHIVE")&&net.n){
     string path=getenv("ARCHIVE");path.resize(path.size()-4);
     auto d=fopen((path+".ideal").c_str(),"w");
     if(d){for(int x:cur.p)fprintf(d,"%d ",x+1);fclose(d);}
     auto h=fopen(getenv("ARCHIVE"),"wb");
     if(h){
      fwrite(&net.n,4,1,h);fwrite(net.p,sizeof(net.p[0]),net.n+1,h);fclose(h);
     }
    }''')
