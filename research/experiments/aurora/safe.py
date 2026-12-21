change('auto p=s.p;int check=0;', 'auto p=s.p;int check=0;bool expired=false;')
change('if(delta+dp[m][i]<=best-f+1e-13||(!(++check&255)&&elapsed()>stop))return;', '''if(expired||delta+dp[m][i]<=best-f+1e-13)return;
  if(!(++check&255)&&elapsed()>stop){expired=true;return;}''')
# Bound layer delay as wall time approaches the limit.
change('    const St&st=curL[si];','    if(!(si&1023)&&elapsed()>deadline)return{};\n    const St&st=curL[si];')
