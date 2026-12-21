s=sub(s,'struct Film{','struct Film{\n'+(D/'slides.inc').read_text())
s=sub(s,'  if(mode==2&&w.total){','''  if(mode==3&&net.n%ratio)slide(s,net.p[net.n-1]);
  if(mode==2&&w.total){''')
