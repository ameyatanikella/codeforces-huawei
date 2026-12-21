s=sub(s,'static void rerank(',(D/'learn.inc').read_text()+'static void rerank(')
s=sub(s,'  int k=count++;\n  while(k&&key[k-1]<value)', '''  if(critic.stamp-critic.last[u][v]<=4)value+=critic.reward[u][v];
  int k=count++;
  while(k&&key[k-1]<value)''')
s=sub(s,'net.save(s,f);offset=1;', 'net.save(s,f);offset=1;critic.teach(s,w,net.n,net.p,scal);')
