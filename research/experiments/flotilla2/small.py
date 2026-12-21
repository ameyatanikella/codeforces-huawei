from pathlib import Path
import subprocess as sp,os
print("case,solver,score")
for path in sorted(Path("bin/flotilla2/small").glob("*.in"))+sorted(Path("research/tests/ex").glob("*.in")):
 for name in ["tack/spinnaker","flotilla2/flotilla2"]:
  output=Path("bin/flotilla2/small")/(path.stem+"_"+name.split("/")[-1]+".out")
  with path.open() as i,output.open("w") as o:sp.run(["bin/"+name],stdin=i,stdout=o,check=True,env=dict(os.environ,ROUTE_TL=".25"))
  score=sp.check_output(["bin/scorer",path,output]).split()[-1].decode()
  print(path.stem,name.split("/")[-1],score,sep=",")
