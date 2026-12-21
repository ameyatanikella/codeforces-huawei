s=s.replace('struct LinkHistory{',(d/'sync.inc').read_text()+'\nstruct LinkHistory{')
s=s.replace(' makeCandidates();',' makeCandidates();timetable.build();')
s=s.replace('blend*fresh-drop*(i+1==j);','blend*fresh-drop*(i+1==j)+timetable.hint[u][v];')
