s=s.replace('static ll fullCost(', 'static ll baseBill=0;\nstatic ll fullCost(').replace('ll ctx=L0,c=0;','ll ctx=L0,c=baseBill;')
s=s.replace(' U=Qsum+100.0*(N-1);',''' for(int i=0;i<N;i++){
  baseBill+=PIN[i]*L0+POUT[i]*O[i];
  int l=lo[i];lo[i]=N-1-hi[i];hi[i]=N-1-l;
  for(int j=0;j<i;j++)swap(SR[i*N+j],SR[j*N+i]);
 }
 fill(POUT.begin(),POUT.end(),0);L0=0;
 swap(pred,succ);swap(PIN,O);
 U=Qsum+100.0*(N-1);''')
s=s.replace('to_string(out[k]+1)','to_string(out[N-1-k]+1)')
