from pathlib import Path
d=Path(__file__).parent
s=Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
i=s.index('static bool chainStep(')
j=s.index('// Track connections',i)
f=s[i:j].replace(' if(g>0){',' int level=prevDepth-depth; ++stats[level][0]; if(g>0){').replace('  Move more,backup;', '  int aBest=0,aBack=0; Move more,backup;').replace('    Move h;', '    int id=t<0?1:t<6?2:t<12?3:t<20?4:5; ++stats[level][id]; Move h;').replace('    auto trial=','    ++stats[level][id+5];auto trial=').replace('if(branch)backup=more','if(branch)aBack=aBest,backup=more').replace('best=gain;more=h','aBest=id;best=gain;more=h').replace('backup=h;','aBack=id;backup=h;').replace('{reply.write(way);return true;}','{++stats[level][aBest+10];reply.write(way);return true;}',1).replace('{reply.write(way);return true;}','{++stats[level][aBack+15];reply.write(way);return true;}').replace('   if(backup.b&&!retried){','   if(backup.b&&!retried){ ++stats[level][20];')
(d/'profile.cpp').write_text(s[:i]+'static long long stats[24][21];\n'+f+s[j:].replace(' fputs(buf.c_str(),stdout);',' fputs(buf.c_str(),stdout);for(auto&r:stats){for(auto x:r)fprintf(stderr,"%lld ",x);fprintf(stderr,"\\n");}'))
