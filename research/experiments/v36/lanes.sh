set -euo pipefail
source low_power_check.sh
export WORKERS=${WORKERS:-4}
bash build.sh counter lanes0 lanes1 lanes2
python3 tracebuild.py counter lanes0 lanes1 lanes2
for arm in counter lanes0 lanes1 lanes2;do
 g++ -O3 -march=native -std=c++20 -DPACKED_FIELDS "$D/record_$arm.cpp" -o "$D/record_$arm"
 "$D/record_$arm"
 for ((i=0;i<48;i++));do "$D/record_$arm" "$i";done >record_"$arm".txt 2>epoch_"$arm".txt
 if [ "$arm" != counter ];then cmp record_counter.txt "record_$arm.txt";fi
done
shasum -a 256 record_{counter,lanes0,lanes1,lanes2}.txt
python3 cftrial.py lanes01 1478413 622733 counter lanes0 lanes1 lanes2 --baseline counter --siblings 2 "$@"
python3 pairedc.py lanes01 --control counter --arms lanes0 lanes1 lanes2
