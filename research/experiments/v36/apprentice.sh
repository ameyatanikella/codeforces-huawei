set -eu
bash build.sh apprentice
python3 mentorrun.py teach1 apprentice ordinary:DRAWS=160 dense:DRAWS=160:SPAN=142:DEG=21:CAP=8
g++ -O3 -march=native -std=c++20 -Wall learnbeam.cpp -o "$D/learnbeam"
"$D/learnbeam" "$D/tutor"
