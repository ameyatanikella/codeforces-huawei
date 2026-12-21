# In the relaxed order the shifted blocks must meet both sides of each window.
rep('  int hiR=n;', '  int hiR=n,loR=1;')
rep('   hiR=min(hiR,right[b-1]);','   loR=max(loR,-left[b-1]);hiR=min(hiR,right[b-1]);')
rep('if(hiR<=0)break;', 'if(loR>hiR)break;')
rep('    if(left[r-1]<b-l)break;', '    if(left[r-1]<b-l||right[r-1]<l-b)break;')
rep('    if(r<=bad||(r<n&&next[r]==r))continue;', '    if(r<b+loR||r<=bad||(r<n&&next[r]==r))continue;')
rep('  // For [l,b) [b,r), growing r only makes the two window tests\n  // harder. The same monotonicity holds for crossing precedence arcs.', '''  // The first block shifts by r-b, in the intersection [loR,hiR].
  // The second shifts by l-b. Its first violation or a crossed arc
  // rules out every longer suffix for the same l,b.''')
