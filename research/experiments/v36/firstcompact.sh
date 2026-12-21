set -euo pipefail
source low_power_check.sh
bash candidatec.sh statwalk statcontact aimslotb steersmall
forms=(statwalk_20 statwalk_23 statcontact_20 statcontact_23 aimslotb_20 aimslotb_23 steersmall_20 steersmall_23)
for arm in "${forms[@]}"; do cp "$D/candidatec/$arm" "$D/$arm"; done
python3 exact36.py tinyc0 "${forms[@]}"
