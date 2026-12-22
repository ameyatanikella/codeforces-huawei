"""v36b checkpoint, including timing failures. Do not replace the v36 evidence."""
from archive36 import root,exp,collect,orders,save
import hashlib,sys,os
target=root/'research/evidence/v36b_evidence.zip'
files={}
collect(files)
# Use the original frozen v36 for comparison even if the working file has changed.
ref='versions/compact/v36.cpp'
frozen=type(root)(os.environ['D'])/'v36.cpp'
if not frozen.is_file(): frozen=root/ref
assert hashlib.sha256(frozen.read_bytes()).hexdigest()=='c4ed8be3b8d86717b502329fa56870e41cf066bc25d950e0a1e96dcb043f6afe'
files[ref]=frozen
for key in list(files):
 p=files[key]
 if p.name.startswith(('isolated36b','bundle36b','make36b','pipeline18','pipeline19')) and p.suffix=='.log':del files[key]
for k in ('versions/compact/v36b.cpp','research/sources/former_names/solver_v36b.cpp','research/sources/former_names/solver_v20.cpp','research/results/analyses/v36b_analysis.md','research/results/scorecards/v36b_default_time.csv','research/results/scorecards/v36b_validation.csv'):
 assert (root/k).is_file()
 files[k]=root/k
orders(files,'guardfresh coraledge graphredo graphfull graphclock graphcheck1 graphcheck2'.split())
save(files,target)
