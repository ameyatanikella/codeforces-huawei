set -euo pipefail
source low_power_check.sh
tag=$1
shift
stamp=${tag}fastlimit
python3 progression.py "$stamp" 0 418276 "$@" --inputs "$D/../cf_local/cases/$tag" --share 0.55
for arm in "$@";do
  if [ "$#" = 1 ];then python3 speedcase.py "$tag" "$stamp" "$arm";fi
done
