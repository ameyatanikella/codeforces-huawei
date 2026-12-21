set -eu
python3 builder.py teachresponse
g++ -O3 -march=native -std=c++20 -I. "$D/teachresponse.cpp" -o "$D/teachresponse"
python3 learnresponse.py
g++ -O3 -march=native -std=c++20 -Wall fitresponse.cpp -o "$D/fitresponse"
"$D/fitresponse" "$D/responsefit"
