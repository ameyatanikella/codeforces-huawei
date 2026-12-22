from pathlib import Path

root = Path(__file__).parent
base = Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
bridges = """   // Fill in valid prefix sets near sampled archive routes. An agent
   // can advance over a short run if none of the skipped jobs precedes it.
   int samples=min({192,r,M-r});
   for(int t=0;t<samples;++t){
    int j=samples==1?r-1:t*(r-1)/(samples-1);
    const int16_t* path=p[j+offset];
    int span=1+(t&1);
    for(int ahead=1;ahead<=span&&k+ahead<N;++ahead){
     int put=path[k+ahead];
     if(lo[put]>k||hi[put]<k||isAnc(put,path[k+ahead-1])){
      if(isAnc(put,path[k+ahead-1]))break;
     }
     for(int back=0;back+ahead<=span&&k>=back;++back){
      int take=path[k-back];
      if(isAnc(put,take))break;
      if(lo[put]>k||hi[put]<k-back||hi[take]<k+1)continue;
      if(y->count>=M)break;
      y->add(bits[j]^key[take]^key[put],trace[j]^tag[take]^tag[put]);
     }
    }
   }
"""
# Check every crossed predecessor for both directions around the current cut.
bridges = bridges.replace(
    '''     if(lo[put]>k||hi[put]<k||isAnc(put,path[k+ahead-1])){
      if(isAnc(put,path[k+ahead-1]))break;
     }
''',
    '''     bool legal=true;
     for(int h=0;h<ahead;++h)if(isAnc(put,path[k+h]))legal=false;
     if(!legal)continue;
''')
bridges = bridges.replace('192,r,M-r','256,r,M-r')
place = '   int q=0;\n   int ref=s.p[k]'
src = base.replace(place,bridges+'\n'+place)
assert src!=base
(root/'bridges.cpp').write_text(src)
