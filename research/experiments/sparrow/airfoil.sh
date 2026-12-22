set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/airfoil.py honeybird waxeye glidedun
bash "$D"/compile.sh tody tody_min honeybird honeybird_min waxeye waxeye_min glidedun
python3 "$D"/lexcmp.py tody honeybird waxeye
for n in honeybird tody waxeye;do
 python3 "$D"/check.py "$n"
 python3 "$D"/resident.py "$n"
done
