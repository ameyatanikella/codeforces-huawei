exec(open('interleave.py').read())
cut('// A trellis of order ideals', 'static void anneal', inc('book'))
add('    if(mainPass&&(iters&4095)==0){', '    if(mainPass&&(iters&65535)==0)net.steer(s,rng);')
rep('   for(;k<4&&q[k]&&q[k]!=tag;k++);','   for(;k<4&&q[k]&&q[k]!=tag;k++){}')
