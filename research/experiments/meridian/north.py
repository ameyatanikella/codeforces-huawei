from build import *
import hashlib
def source():
 z=Path('research/sources/former_names/solver_apexr1a.cpp').read_text()
 assert z==(Path('bin/apex915/apexr1a.cpp')).read_text()
 raw=Path('versions/compact/apexr1a.cpp').read_bytes()
 assert hashlib.sha256(raw).hexdigest()=='cfa61931d3c0f6e07e922d57abed5ab114ebad07e509687c174bceb49d860658'
 assert raw==Path('bin/apex915/apexr1a_min.cpp').read_bytes()
 return z
def fixed(z):
 # Rebuilding the shortlist in the same orientation must preserve the
 # discounted join estimates. The first pass, reversal and repricing
 # already rewrite the full table in the correct orientation.
 z=replace(z,';FV[u][v]=0.f;}FV_invQG=0;', ';}')
 return z
def corrected(z,flag=0):
 z=fixed(z)
 if flag&1:z=z.replace('0.005*scal','(3e-8+300.*fabs(s.invQG-FV_invQG))')
 if flag&2:z=z.replace('limitR=.50;','limitR=.34;').replace('fade=.058;','fade=.075;')
 if flag&4:z=z.replace(',.16,4.0);',',.04,4.0);')
 if flag&8:z=z.replace('retried=2;','retried=1;')
 return z
def proof(z):
 z=replace(z,'static int retried;', '''static long cold=0,allRoots=0;
static double lowFrac=2.,highFrac=0.,part=0.;
static int retried;''')
 z=replace(z,' if(depth==prevDepth)retried=2;', ''' if(depth==prevDepth){
  retried=2;++allRoots;
  if(FV_invQG==0){
   ++cold;lowFrac=min(lowFrac,part);highFrac=max(highFrac,part);
  }
 }''')
 z=replace(z,'fraction=frac;', 'fraction=frac;part=frac;')
 return replace(z,'purse.reset();closeWindows();',r'''purse.reset();closeWindows();
 fprintf(stderr,"roots %ld zero %ld range %.6f %.6f\n",allRoots,cold,lowFrac,highFrac);''')
def diagnostic(z):
 a=proof(z)
 b=proof(fixed(z))
 c='#ifdef CORRECTED\n'
 return replace(a,';FV[u][v]=0.f;}FV_invQG=0;', ';\n#ifndef CORRECTED\n FV[u][v]=0.f;\n#endif\n }\n#ifndef CORRECTED\n FV_invQG=0;\n#endif')
def logprobe():
 from panel import cases
 out=B/'northprobe.out'
 for f in cases('dag4147:1:0:3,wide38681:0:0:3'):
  for i in [0,1]:
   with f.open()as fi,out.open('w')as fo:
    p=sp.run([B/('northTrace'+str(i))],stdin=fi,stdout=fo,stderr=sp.PIPE,text=True,env=dict(os.environ,ROUTE_TL='1.1'),timeout=70,check=True)
   x=sp.check_output([B/'scorer',f,out],text=True)
   print(f.stem,i,p.stderr.strip(),x.split()[-1],flush=True)
if __name__=='__main__':
 from cpu import cpu
 z=source()
 if len(sys.argv)==1:
  print(len(z),len(fixed(z)),len(proof(z)))
 else:
  for a in sys.argv[1:]:
   if a=='release':
    p=Path('versions/compact/apexr1a.cpp')
    compile_one('apexr1a_ref',p.read_text(),output='apexr1a')
   elif a=='trace':
    for k,x in enumerate([z,fixed(z)]):compile_one('northTrace'+str(k),cpu(proof(x)))
    logprobe()
   elif a=='controls':
    from cpu import cpumany,published
    cpumany(published(['apexr1a'])|{'north'+str(k):corrected(z,k)for k in [0,1,2,4,8]})
