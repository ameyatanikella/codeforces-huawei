set -eu
d=research/experiments/tidepool
while [ ! -s $d/inheritance.csv ];do sleep 2;done
python3 $d/swift.py
for tag in skylinereplay sprintreplay deckreplay;do
 clang++ -march=native -O3 -std=c++23 bin/stride/$tag.cpp -o bin/stride/$tag
done
for item in port50 cabin50;do
 python3 $d/four.py timed$item $item 1.2 base:deckreplay clean:skylinereplay packed:sprintreplay
 python3 $d/equalwork.py timed$item
 python3 $d/audit.py timed$item
done
python3 $d/time_report.py
