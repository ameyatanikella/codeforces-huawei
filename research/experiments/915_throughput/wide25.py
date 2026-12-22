from pathlib import Path
s=Path('target24.cpp').read_text()
s=s[:s.index('static void posterior(')]+s[s.index('static bool build(State&cur'):]
s=s.replace('static float odds[505][505];','').replace('if(mask24&1)swap(odds[i][j],odds[j][i]);','')
s=s.replace('if(mask24&1)a+=clamp(-odds[u][v]*2/unit,0.,1.);','').replace('a/((mask24&5)==5?2:1)','a')
s=s.replace('mask24=N>=50?atoi(envs("TUNE","0")):0;','mask24=(N>=50&&mobility>.68*N*N&&M>0&&M<2*N)?6:0;').replace('if(mask24&1)posterior(cur.p);','fprintf(stderr,"wide=%d ",mask24);')
Path('wide25.cpp').write_text(s)
s=s.replace(' propagateWindows();',' int rawSpan=0;for(int i=0;i<N;i++)rawSpan+=hi[i]-lo[i];\n propagateWindows();').replace('mobility>.68','rawSpan>.68')
Path('raw25.cpp').write_text(s)
