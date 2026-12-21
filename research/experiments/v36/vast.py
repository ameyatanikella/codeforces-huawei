exec(open("cascade.py").read())
rep('int M=9,K=24,H=32768,W=512','int M=9,K=24,H=262144,W=4096')
rep('int b=hh>>(32-15);','int b=hh>>(32-18);')
