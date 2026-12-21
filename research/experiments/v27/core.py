from pathlib import Path
exec(open("base.py").read())
cut(' // The production caller in v26b',' int v=w.delta(s,m,old,no);')
cut(' bool broken=hiX>=0;', ' if(g>0){')
rep('int trials=broken?16:span?nextK:0;', 'int trials=span?nextK:0;')
cut('   if(broken){','    int z=(t>>1)%span;', '   {\n')
pre(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr,"%ld/%ld",accepted,iters);')
