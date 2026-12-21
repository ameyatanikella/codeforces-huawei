set -eu
while [ ! -s mechanism.log ]|| ! grep -q 'cases with any events' mechanism.log;do sleep 1;done
python3 joint_check.py >joint_check.log
bash bounds.sh >bounds.log 2>&1
bash s14.sh >log14 2>&1
